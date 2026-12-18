#include "BattleLeve.h"

#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Manager/TerritoryMgr.h>
#include <Manager/PlayerMgr.h>
#include <xiv_offline/OfflineMode.h>
#include <xiv_offline/OfflineRules.h>
#include <xiv_offline/OfflineParty.h>
#include <Util/Util.h>
#include <sstream>
#include <Network/Util/PacketUtil.h>
#include <Territory/Territory.h>
#include <Util/UtilMath.h>
#include <Service.h>
#include <fstream>
#include <nlohmann/json.hpp>

namespace Sapphire::World::BattleLeve
{
  namespace
  {
    struct Target
    {
      uint32_t base;
      uint32_t name;
      uint8_t level;
    };

    struct Trial
    {
      uint32_t quest;
      uint16_t territory;
      uint8_t sequence;
      uint8_t level;
      uint32_t layout;
      uint32_t marker;
      Common::Vector3 center;
      uint8_t count;
      uint32_t seconds;
      uint32_t id;
      std::string name;
      uint32_t base;
      uint32_t enemy;
      uint32_t exp;
      uint32_t gil;
      std::vector< Target > targets;
    };

    const std::vector< Trial >& trials()
    {
      static const auto definitions = [] {
        std::vector< Trial > rows;
        std::ifstream input( "data/battleLeves.json" );
        if( !input )
          return rows;
        const auto data = nlohmann::json::parse( input );
        for( const auto& row : data )
        {
          const auto& pos = row.at( "center" );
          Trial trial{ row.at( "quest" ), row.at( "territory" ), row.at( "sequence" ), row.at( "level" ),
                       row.at( "layout" ), row.at( "marker" ), { pos.at( 0 ), pos.at( 1 ), pos.at( 2 ) },
                       row.at( "count" ), row.at( "seconds" ), row.at( "leve" ),
                       row.value( "name", std::string{} ), row.value( "base", 0u ), row.value( "enemy", 0u ),
                       row.value( "exp", 0u ), row.value( "gil", 0u ) };
          if( row.contains( "targets" ) )
          {
            for( const auto& group : row.at( "targets" ) )
            {
              Target target{ group.at( "base" ), group.at( "enemy" ), group.at( "level" ) };
              const auto count = group.at( "count" ).get< uint8_t >();
              trial.targets.insert( trial.targets.end(), count, target );
            }
            if( trial.targets.size() != trial.count )
              continue;
          }
          if( trial.count && trial.count <= 8 && trial.seconds )
            rows.push_back( trial );
        }
        return rows;
      }();
      return definitions;
    }

    struct Attempt
    {
      const Trial* trial;
      uint64_t expires;
      std::weak_ptr< Sapphire::Territory > zone;
      std::vector< std::weak_ptr< Entity::BNpc > > enemies;
      uint8_t defeated = 0;
    };

    std::unordered_map< uint32_t, Attempt > attempts;

    void reply( Entity::Player& player, const std::string& message )
    {
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, message );
    }

    bool start( Entity::Player& player, const Trial& trial, uint64_t tick )
    {
      auto quest = player.getQuest( trial.quest );
      auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( player.getTerritoryId() );
      if( !pZone )
        return false;
      Attempt attempt{ &trial, tick + trial.seconds * 1000ULL, pZone, {} };
      Encounter::EncounterBNpc actor{};
      actor.layoutId = trial.layout;
      actor.baseId = trial.base;
      actor.nameId = trial.enemy;
      actor.type = Common::BNpcType::Enemy;
      for( uint8_t i = 0; i < trial.count; ++i )
      {
        if( quest && quest->getBitFlag16( i + 1 ) )
        {
          attempt.enemies.emplace_back();
          continue;
        }
        if( !trial.targets.empty() )
        {
          const auto& target = trial.targets[ i ];
          actor.baseId = target.base;
          actor.nameId = target.name;
          actor.level = target.level;
        }

        auto point = trial.center;
        point.x += ( i % 3 - 1 ) * 2.f;
        point.z += 3.f + ( i / 3 ) * 2.f;
        auto pEnemy = pZone->createEncounterBNpc( actor, trial.marker, trial.level, point );
        if( !pEnemy )
        {
          attempts.emplace( player.getId(), std::move( attempt ) );
          leave( player );
          return false;
        }
        pEnemy->setTriggerOwnerId( player.getId() );
        pZone->pushActor( pEnemy );
        attempt.enemies.emplace_back( pEnemy );
      }
      attempts.emplace( player.getId(), std::move( attempt ) );
      return true;
    }
  }// namespace

  bool handleCommand( Entity::Player& player, const std::string& message )
  {
    if( !Common::isOfflineSession() || message.compare( 0, 5, "!leve" ) )
      return false;
    std::istringstream input( message );
    std::string command;
    std::string option;
    input >> command >> option;
    if( command != "!leve" )
      return false;

    const auto it = attempts.find( player.getId() );
    if( it != attempts.end() )
    {
      if( option == "cancel" )
      {
        leave( player );
        reply( player, "Leve stopped." );
      }
      else
        reply( player, "A leve is already active. Use !leve cancel to withdraw." );
      return true;
    }

    std::string choices;
    for( const auto& trial : trials() )
    {
      if( trial.sequence || trial.territory != player.getTerritoryTypeId() || !player.isQuestCompleted( trial.quest ) )
        continue;
      choices += " " + std::to_string( trial.id ) + " " + trial.name;
      if( option != std::to_string( trial.id ) )
        continue;

      const auto role = player.getRole();
      if( !player.isLoadingComplete() || !player.isAlive() || player.isOccupiedByEvent() || player.isInCombat() ||
          player.hasAction() || player.getLevel() < trial.level || role == Common::Role::None ||
          role == Common::Role::Crafter || role == Common::Role::Gatherer )
        reply( player, "Use a combat class of level " + std::to_string( trial.level ) + " or higher outside combat." );
      else if( Common::Util::distance( player.getPos(), trial.center ) > 12.f )
      {
        const auto delta = trial.center - player.getPos();
        reply( player, "Travel " + std::to_string( static_cast< int >( std::abs( delta.x ) ) ) +
          ( delta.x > 0 ? " yalms east, " : " yalms west, " ) +
          std::to_string( static_cast< int >( std::abs( delta.z ) ) ) + ( delta.z > 0 ? " south." : " north." ) );
      }
      else if( start( player, trial, Common::Util::getTimeMs() ) )
        reply( player, trial.name + " started. Defeat " + std::to_string( trial.count ) + " targets." );
      else
        reply( player, "Unable to start this leve." );
      return true;
    }
    reply( player, choices.empty() ? "No unlocked battle leves here." : "Use !leve <number>." + choices );
    return true;
  }

  void leave( Entity::Player& player )
  {
    const auto it = attempts.find( player.getId() );
    if( it == attempts.end() )
      return;

    auto attempt = std::move( it->second );
    attempts.erase( it );
    if( auto pZone = attempt.zone.lock() )
    {
      for( auto& weak : attempt.enemies )
      {
        if( auto pEnemy = weak.lock(); pEnemy && pEnemy->isAlive() && pZone->getBNpcs().count( pEnemy->getId() ) )
        {
          pEnemy->hateListClear();
          pZone->removeActor( pEnemy );
        }
      }
    }
  }

  void update( Entity::Player& player, uint64_t tick )
  {
    const auto it = attempts.find( player.getId() );
    if( it != attempts.end() )
    {
      const auto& attempt = it->second;
      auto quest = player.getQuest( attempt.trial->quest );
      auto pZone = attempt.zone.lock();
      if( ( attempt.trial->sequence && ( !quest || quest->getSeq() != attempt.trial->sequence ) ) ||
          attempt.defeated >= attempt.trial->count || !pZone || pZone->getGuId() != player.getTerritoryId() ||
          !player.isAlive() || tick >= attempt.expires || Common::Util::distance( player.getPos(), attempt.trial->center ) > 60.f )
        leave( player );
      return;
    }

    if( !player.isAlive() || !player.isLoadingComplete() || player.isOccupiedByEvent() || player.isInCombat() ||
        player.getRole() == Common::Role::Crafter || player.getRole() == Common::Role::Gatherer )
      return;

    for( const auto& trial : trials() )
    {
      if( !trial.sequence || player.getTerritoryTypeId() != trial.territory || Common::Util::distance( player.getPos(), trial.center ) > 12.f )
        continue;
      auto quest = player.getQuest( trial.quest );
      if( !quest || quest->getSeq() != trial.sequence )
        continue;

      start( player, trial, tick );
      return;
    }
  }

  void credit( Entity::Player& player, Entity::BNpc& enemy )
  {
    const auto it = attempts.find( player.getId() );
    if( it == attempts.end() || enemy.getTriggerOwnerId() != player.getId() )
      return;

    auto& attempt = it->second;
    if( attempt.defeated >= attempt.trial->count || player.getTerritoryId() != enemy.getTerritoryId() ||
        Common::Util::getTimeMs() >= attempt.expires )
      return;
    if( !attempt.trial->sequence )
    {
      for( auto& weak : attempt.enemies )
      {
        if( weak.lock().get() != &enemy )
          continue;

        weak.reset();
        const auto& trial = *attempt.trial;
        ++attempt.defeated;
        reply( player, trial.name + " " + std::to_string( attempt.defeated ) + "/" + std::to_string( trial.count ) );
        if( attempt.defeated == trial.count )
        {
          const auto& rules = OfflineRules::get();
          auto& mgr = Common::Service< Manager::PlayerMgr >::ref();
          const auto exp = mgr.onGainExp( player, OfflineRules::scale( trial.exp, rules.leveExp ) );
          OfflineParty::creditQuest( player, exp );
          const auto gil = OfflineRules::scale( trial.gil, rules.leveGil );
          if( gil )
            player.addCurrency( Common::CurrencyType::Gil, gil );
        }
        return;
      }
      return;
    }
    auto quest = player.getQuest( attempt.trial->quest );
    if( !quest || quest->getSeq() != attempt.trial->sequence )
      return;
    for( uint8_t i = 0; i < attempt.enemies.size(); ++i )
    {
      if( attempt.enemies[ i ].lock().get() != &enemy || quest->getBitFlag16( i + 1 ) )
        continue;
      quest->setBitFlag16( i + 1, true );
      quest->setUI8AL( quest->getUI8AL() + 1 );
      if( quest->getUI8AL() == attempt.trial->count )
        quest->setSeq( 255 );
      player.updateQuest( *quest );
      return;
    }
  }
}
