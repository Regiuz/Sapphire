#include "BattleLeve.h"

#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Event/EventDefs.h>
#include <Event/Director.h>
#include <AI/Controller/Controller.h>
#include <Manager/ActionMgr.h>
#include <Manager/WarpMgr.h>
#include <Navi/NaviProvider.h>
#include <Exd/ExdData.h>
#include <Manager/EventMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Manager/PlayerMgr.h>
#include <xiv_offline/OfflineMode.h>
#include <xiv_offline/OfflineRules.h>
#include <Util/Util.h>
#include <sstream>
#include <Network/Util/PacketUtil.h>
#include <Territory/Territory.h>
#include <Util/UtilMath.h>
#include <Service.h>
#include <fstream>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <Network/CommonActorControl.h>
#include <Network/PacketContainer.h>
#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include "WorldServer.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // 3.3 after_login.xml, in order between the quest list and grand company data.
  struct FFXIVIpcGuildleves : FFXIVIpcBasePacket< Guildleves >
  {
    std::array< Sapphire::World::LeveEntry, 16 > slots;
  };

  struct FFXIVIpcLeveCompleteFlags : FFXIVIpcBasePacket< LeveCompleteFlags >
  {
    std::array< uint8_t, 200 > completed;
  };

  struct FFXIVIpcLeveAllowances : FFXIVIpcBasePacket< LeveAllowances >
  {
    uint32_t lastRefresh;
    uint8_t balance;
    uint8_t padding[ 11 ];
  };

  static_assert( sizeof( FFXIVIpcGuildleves ) == 160 );
  static_assert( sizeof( FFXIVIpcLeveCompleteFlags ) == 200 );
  static_assert( sizeof( FFXIVIpcLeveAllowances ) == 16 );
}

namespace Sapphire::World
{
  LeveEntry* LeveJournal::find( uint16_t id )
  {
    for( auto& slot : slots )
      if( slot.id == id )
        return &slot;
    return nullptr;
  }

  bool LeveJournal::refresh( uint32_t now )
  {
    const auto boundary = now - now % Period;
    if( boundary <= lastRefresh )
      return false;
    // The first grant is one period. Advance the clock even at the cap.
    const auto periods = lastRefresh ? ( boundary - lastRefresh ) / Period : 1u;
    allowances = static_cast< uint8_t >( std::min< uint32_t >( Limit, allowances + periods * 3 ) );
    lastRefresh = boundary;
    return true;
  }

  bool LeveJournal::hasCompleted( uint16_t id ) const
  {
    return id && id / 8 < completed.size() && ( completed[ id / 8 ] & ( 0x80 >> ( id % 8 ) ) );
  }

  void LeveJournal::markComplete( uint16_t id )
  {
    if( id && id / 8 < completed.size() )
      completed[ id / 8 ] |= 0x80 >> ( id % 8 );
  }

  std::vector< uint8_t > LeveJournal::saveSlots() const
  {
    std::vector< uint8_t > bytes( sizeof( slots ) );
    std::memcpy( bytes.data(), slots.data(), bytes.size() );
    return bytes;
  }

  void LeveJournal::load( const std::vector< uint8_t >& entries, const std::vector< uint8_t >& history,
                          uint32_t refreshTime, uint32_t balance )
  {
    slots.fill( {} );
    completed.fill( 0 );
    if( entries.size() == sizeof( slots ) )
      std::memcpy( slots.data(), entries.data(), entries.size() );
    if( history.size() == completed.size() )
      std::copy( history.begin(), history.end(), completed.begin() );
    lastRefresh = refreshTime;
    allowances = static_cast< uint8_t >( std::min< uint32_t >( Limit, balance ) );
    for( auto& slot : slots )
    {
      if( !slot.id || slot.id / 8 >= completed.size() || find( slot.id ) != &slot ||
          ( slot.sequence != LeveEntry::Accepted && slot.sequence != LeveEntry::Active &&
            slot.sequence != LeveEntry::Failed && slot.sequence != LeveEntry::Complete ) )
        slot = {};
      // Combat actors do not survive a server restart.
      else if( slot.sequence == LeveEntry::Active )
        slot.sequence = LeveEntry::Failed;
    }
  }
}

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
      std::string directions;
      std::string turnIn;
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
                       row.value( "exp", 0u ), row.value( "gil", 0u ), {},
                       row.value( "directions", std::string{} ), row.value( "turnIn", std::string{} ) };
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
          if( trial.id && trial.id < 1600 && trial.count && trial.count <= 8 && trial.seconds )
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
      Event::Director director;
      uint8_t difficulty;
      bool pursuing = false;
      uint64_t returnDeadline = 0;
      uint8_t startingClass = 0;
      bool changedClass = false;
      std::array< uint64_t, 8 > nextBreath{};

      Attempt( const Trial& row, uint64_t tick, const std::shared_ptr< Sapphire::Territory >& territory, uint8_t offset )
        : trial( &row ), expires( tick + row.seconds * 1000ULL ), zone( territory ),
          director( Event::Director::BattleLeve, static_cast< uint16_t >( row.id ) ), difficulty( offset )
      {
      }
    };

    std::unordered_map< uint32_t, Attempt > attempts;
    constexpr float StartRadius = 12.f;
    constexpr uint32_t BentbranchTrial = 546;
    constexpr uint32_t TierneyAssignment = 393217;
    constexpr uint32_t TierneyActor = 1672782;
    constexpr uint32_t BentbranchQuest = 65756;
    constexpr uint8_t GameStart = 0, GameResult = 1;

    void updateObjectives( Entity::Player& player, Attempt& attempt )
    {
      auto& director = attempt.director;
      // BattleLevePursuit reads the first entry count from AH, game state
      // from EH and game sequence from EL. State 4 switches to objective 2.
      director.setDirectorSequence( attempt.pursuing ? 2 : 1 );
      director.setDirectorVar( 0, attempt.defeated, 0 );
      if( attempt.trial->id == BentbranchTrial )
        director.setDirectorVar( 4, attempt.pursuing ? 4 : 1, attempt.pursuing ? 2 : 1 );
      if( player.isDirectorInitialized() )
        director.sendDirectorVars( player );
    }

    void sync( Entity::Player& player, Attempt& attempt, uint64_t now )
    {
      if( attempt.defeated >= attempt.trial->count )
      {
        attempt.director.sendDirectorVars( player );
        return;
      }
      auto id = attempt.director.getDirectorId();
      const auto seconds = attempt.expires > now ? ( attempt.expires - now + 999 ) / 1000 : 0;
      // LeveStart runs in the client's Lua notice handler. Sending it alongside
      // DirectorInit loses the notice while BattleLevePursuit is still loading.
      const bool firstSync = !player.isDirectorInitialized();
      player.setDirectorInitialized( true );
      updateObjectives( player, attempt );
      Network::Util::Packet::sendActorControlSelf( player, player.getId(), Network::ActorControl::DirectorUpdate,
                                                  id, 0x80000000, 1 );
      Network::Util::Packet::sendActorControlSelf( player, player.getId(), Network::ActorControl::DirectorUpdate,
                                                  id, 0x40000004, static_cast< uint32_t >( seconds ) );
      if( firstSync )
        Common::Service< Manager::EventMgr >::ref().sendNotice( player, id, GameStart, { 1, 0 } );
    }
    constexpr auto LevequestUnlock = static_cast< Common::UnlockEntry >( 5 );

    bool canRegister( Entity::Player& player, const Trial& trial )
    {
      const auto role = player.getRole();
      return player.isLoadingComplete() && player.isAlive() &&
             !player.isInCombat() && !player.hasAction() && player.getLevel() >= trial.level &&
             role != Common::Role::None && role != Common::Role::Crafter && role != Common::Role::Gatherer;
    }

    bool canStart( Entity::Player& player, const Trial& trial )
    {
      return !player.isOccupiedByEvent() && canRegister( player, trial );
    }

    uint8_t savedKills( Quest& quest, const Trial& trial )
    {
      uint8_t count = 0;
      for( uint8_t i = 1; i <= trial.count; ++i )
        if( quest.getBitFlag16( i ) )
          ++count;
      return count;
    }

    void reply( Entity::Player& player, const std::string& message )
    {
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, message );
    }

    void sendBalance( Entity::Player& player )
    {
      using namespace Network::Packets;
      auto packet = makeZonePacket< WorldPackets::Server::FFXIVIpcLeveAllowances >( player.getId() );
      const auto& journal = player.getLeveJournal();
      packet->data() = {};
      packet->data().lastRefresh = journal.lastRefresh;
      packet->data().balance = journal.allowances;
      Common::Service< WorldServer >::ref().queueForPlayer( player.getCharacterId(), packet );
    }

    void publish( Entity::Player& player, bool history = false )
    {
      using namespace Network::Packets;
      auto& server = Common::Service< WorldServer >::ref();
      const auto& journal = player.getLeveJournal();
      auto list = makeZonePacket< WorldPackets::Server::FFXIVIpcGuildleves >( player.getId() );
      list->data().slots = journal.slots;
      server.queueForPlayer( player.getCharacterId(), list );
      if( history )
      {
        auto flags = makeZonePacket< WorldPackets::Server::FFXIVIpcLeveCompleteFlags >( player.getId() );
        flags->data().completed = journal.completed;
        server.queueForPlayer( player.getCharacterId(), flags );
      }
      sendBalance( player );
    }

    const Trial* definition( uint32_t id )
    {
      for( const auto& trial : trials() )
        if( trial.id == id )
          return &trial;
      return nullptr;
    }

    bool eligible( Entity::Player& player, const Trial& trial )
    {
      if( !trial.sequence )
        return player.isQuestCompleted( trial.quest );
      auto quest = player.getQuest( trial.quest );
      return quest && quest->getSeq() == trial.sequence;
    }

    bool chargeAllowance( Entity::Player& player, const Trial& trial )
    {
      auto& journal = player.getLeveJournal();
      journal.refresh( Common::Util::getTimeSeconds() );
      if( trial.sequence && trial.id != BentbranchTrial )
        return true;
      if( !journal.allowances )
      {
        reply( player, "No leve allowances remain." );
        return false;
      }
      --journal.allowances;
      return true;
    }

    LeveEntry* accept( Entity::Player& player, const Trial& trial, bool restoring = false )
    {
      auto& journal = player.getLeveJournal();
      if( auto slot = journal.find( trial.id ) )
        return slot;
      auto slot = journal.find( 0 );
      if( !slot )
      {
        reply( player, "Your levequest journal is full." );
        return nullptr;
      }
      if( !restoring && !chargeAllowance( player, trial ) )
        return nullptr;
      *slot = {};
      slot->id = static_cast< uint16_t >( trial.id );
      slot->sequence = LeveEntry::Accepted;
      slot->seed = static_cast< uint16_t >( Common::Util::getTimeSeconds() );
      return slot;
    }

    // Trial leves belong to their parent quest. Restore them for characters
    // whose quest predates the journal, including saves awaiting turn-in.
    bool reconcile( Entity::Player& player, const Trial& trial )
    {
      auto& journal = player.getLeveJournal();
      auto slot = journal.find( trial.id );
      const auto quest = player.getQuest( trial.quest );
      if( !quest || ( quest->getSeq() != trial.sequence && quest->getSeq() != 255 ) )
      {
        if( !slot )
          return false;
        *slot = {};
        return true;
      }
      // These regional quest rows do not carry the levemete map unlock.
      player.setRewardFlag( LevequestUnlock );
      if( trial.id == BentbranchTrial && journal.hasCompleted( trial.id ) )
        return false;
      const bool created = !slot;
      if( !slot )
        slot = accept( player, trial, true );
      // Reconnecting to an existing trial must not spend another allowance.
      if( slot && slot->sequence == LeveEntry::Failed && quest->getSeq() == trial.sequence )
      {
        slot->sequence = LeveEntry::Accepted;
        return true;
      }
      if( slot && quest->getSeq() == 255 && slot->sequence != LeveEntry::Complete )
      {
        slot->sequence = LeveEntry::Complete;
        slot->clearClass = static_cast< uint8_t >( player.getClass() );
        return true;
      }
      return created && slot;
    }

    void progress( Entity::Player& player, const Trial& trial, unsigned count )
    {
      reply( player, trial.name + " (" + std::to_string( count ) + "/" + std::to_string( trial.count ) + ")" );
    }

    bool start( Entity::Player& player, const Trial& trial, LeveEntry& slot, uint64_t tick, uint8_t difficulty )
    {
      auto quest = player.getQuest( trial.quest );
      auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( player.getTerritoryId() );
      if( !pZone )
        return false;
      Attempt attempt( trial, tick, pZone, difficulty );
      std::vector< Entity::BNpcPtr > spawns;
      attempt.startingClass = static_cast< uint8_t >( player.getClass() );
      if( trial.sequence && quest )
        attempt.defeated = savedKills( *quest, trial );
      Encounter::EncounterBNpc actor{};
      actor.layoutId = trial.layout;
      actor.baseId = trial.base;
      actor.nameId = trial.enemy;
      actor.type = Common::BNpcType::Enemy;
      for( uint8_t i = 0; i < trial.count; ++i )
      {
        if( trial.sequence && quest && quest->getBitFlag16( i + 1 ) )
        {
          attempt.enemies.emplace_back();
          continue;
        }
        if( !trial.targets.empty() )
        {
          const auto& target = trial.targets[ i ];
          actor.baseId = target.base;
          actor.nameId = target.name;
          actor.level = target.level + difficulty;
        }

        auto point = trial.center;
        point.x += ( i % 3 - 1 ) * 2.f;
        point.z += 3.f + ( i / 3 ) * 2.f;
        if( trial.id == BentbranchTrial )
        {
          const Common::Vector3 offsets[] = { { -8.f, 0.f, 4.f }, { 1.f, 0.f, -6.f }, { 7.f, 0.f, 6.f } };
          if( auto nav = pZone->getNaviProvider(); nav && i < std::size( offsets ) )
          {
            const auto candidate = trial.center + offsets[ i ];
            auto pos = nav->findNearestPosition( candidate.x, candidate.y, candidate.z );
            if( Common::Util::distance( candidate, pos ) < 5.f && nav->isPointReachable( pos, trial.center ) )
              point = pos;
          }
        }
        auto pEnemy = pZone->createEncounterBNpc( actor, trial.marker, trial.level + difficulty, point );
        if( !pEnemy )
          return false;
        pEnemy->setTriggerOwnerId( player.getId() );
        pEnemy->setDirectorId( attempt.director.getDirectorId() );
        if( trial.id == BentbranchTrial )
          pEnemy->setFlag( Entity::NoRoam );
        spawns.push_back( pEnemy );
        attempt.enemies.emplace_back( pEnemy );
      }
      // Stage the full group before publishing. The client must know the
      // director before receiving the NPC spawns carrying its content ID.
      if( spawns.empty() )
        return false;
      auto& active = attempts.emplace( player.getId(), std::move( attempt ) ).first->second;
      slot.flags = ( slot.flags & ~7u ) | difficulty;
      slot.sequence = LeveEntry::Active;
      publish( player );
      player.setDirectorId( active.director.getDirectorId() );
      player.setDirectorInitialized( false );
      active.director.sendDirectorInit( player );
      for( auto& enemy : spawns )
        pZone->pushActor( enemy );
      if( trial.sequence && quest && !trial.directions.empty() )
      {
        if( active.defeated )
          progress( player, trial, active.defeated );
      }
      return true;
    }

    void stop( Entity::Player& player, const Trial& trial, const char* reason, Result result = Retired )
    {
      auto it = attempts.find( player.getId() );
      if( it != attempts.end() )
        Common::Service< Manager::EventMgr >::ref().sendNotice( player, it->second.director.getDirectorId(), GameResult, { result } );
      leave( player );
      reply( player, reason );
      if( trial.sequence && !trial.directions.empty() && Common::Util::distance( player.getPos(), trial.center ) <= StartRadius )
      {
        reply( player, "Progress saved. Choose Initiate in Journal > Levequests to retry." );
      }
    }
  }// namespace

  bool syncDirector( Entity::Player& player )
  {
    auto it = attempts.find( player.getId() );
    if( it == attempts.end() || player.getDirectorId() != it->second.director.getDirectorId() )
      return false;
    sync( player, it->second, Common::Util::getTimeMs() );
    return true;
  }

  void sendJournal( Entity::Player& player )
  {
    if( !Common::isOfflineSession() )
      return;
    auto& journal = player.getLeveJournal();
    for( const auto& trial : trials() )
    {
      if( !trial.sequence )
        continue;
      reconcile( player, trial );
      if( player.isQuestCompleted( trial.quest ) )
      {
        player.setRewardFlag( LevequestUnlock );
        journal.markComplete( trial.id );
      }
    }
    if( journal.lastRefresh || std::any_of( trials().begin(), trials().end(), [ & ]( const Trial& trial ) {
          return player.isQuestCompleted( trial.quest );
        } ) )
      journal.refresh( Common::Util::getTimeSeconds() );
    publish( player, true );
  }

  void onQuestChanged( Entity::Player& player, uint16_t questId, bool finished )
  {
    if( !Common::isOfflineSession() )
      return;
    for( const auto& trial : trials() )
    {
      if( !trial.sequence || static_cast< uint16_t >( trial.quest ) != questId )
        continue;
      auto& journal = player.getLeveJournal();
      if( finished )
      {
        player.setRewardFlag( LevequestUnlock );
        journal.markComplete( trial.id );
        journal.refresh( Common::Util::getTimeSeconds() );
      }
      if( reconcile( player, trial ) || finished )
        publish( player, finished );
      return;
    }
  }

  bool initiate( Entity::Player& player, const Trial& trial, uint32_t difficulty, uint64_t tick )
  {
    auto& journal = player.getLeveJournal();
    auto slot = journal.find( trial.id );
    if( !slot || slot->sequence != LeveEntry::Accepted || attempts.count( player.getId() ) ||
        !eligible( player, trial ) || difficulty > 4 )
      return false;
    if( !canStart( player, trial ) )
    {
      reply( player, "Use a combat class of level " + std::to_string( trial.level ) + " or higher outside combat." );
      return false;
    }
    if( player.getTerritoryTypeId() != trial.territory )
    {
      reply( player, "Travel to the levequest area before initiating." );
      return false;
    }
    if( Common::Util::distance( player.getPos(), trial.center ) > 40.f )
    {
      const auto delta = trial.center - player.getPos();
      reply( player, "Travel " + std::to_string( static_cast< int >( std::abs( delta.x ) ) ) +
        ( delta.x > 0 ? " yalms east, " : " yalms west, " ) +
        std::to_string( static_cast< int >( std::abs( delta.z ) ) ) + ( delta.z > 0 ? " south." : " north." ) );
      return false;
    }
    if( !start( player, trial, *slot, tick, static_cast< uint8_t >( difficulty ) ) )
    {
      reply( player, "Unable to start this leve. It remains in your journal." );
      return false;
    }
    if( trial.id == BentbranchTrial && player.getLevel() > trial.level + difficulty + 1 )
      reply( player, "Your level exceeds the recommended level. Levequest EXP will be reduced." );
    if( !trial.sequence )
      reply( player, trial.name + " started. Defeat " + std::to_string( trial.count ) + " targets." );
    return true;
  }

  void handleJournal( Entity::Player& player, uint32_t command, uint32_t id, uint32_t difficulty )
  {
    using namespace Network::ActorControl;
    if( !Common::isOfflineSession() || !player.isLoadingComplete() )
      return;
    auto& journal = player.getLeveJournal();
    auto trial = definition( id );
    auto slot = trial ? journal.find( trial->id ) : nullptr;
    if( !slot || slot->sequence == LeveEntry::Complete || !eligible( player, *trial ) )
      return;

    const auto it = attempts.find( player.getId() );
    const bool running = it != attempts.end() && it->second.trial == trial;
    switch( command )
    {
      case START_GUILDLEVE:
        initiate( player, *trial, difficulty, Common::Util::getTimeMs() );
        return;
      case RETIRE_GUILDLEVE:
        if( running )
          stop( player, *trial, "Leve stopped." );
        return;
      case CANCEL_GUILDLEVE:
        if( running )
          leave( player );
        *slot = {};
        if( trial->id == BentbranchTrial )
        {
          auto quest = player.getQuest( trial->quest );
          quest->setSeq( 1 );
          for( uint8_t i = 1; i <= trial->count; ++i )
            quest->setBitFlag16( i, false );
          player.updateQuest( *quest );
          reply( player, "Trial withdrawn. Speak with Tierney to accept it again." );
        }
        else if( trial->sequence )
          reply( player, "Trial withdrawn. Use !leve accept " + std::to_string( id ) + " to resume." );
        break;
      case RETRY_GUILDLEVE:
        if( slot->sequence != LeveEntry::Failed || it != attempts.end() )
          return;
        if( !chargeAllowance( player, *trial ) )
          return;
        slot->sequence = LeveEntry::Accepted;
        break;
      case CHANGE_GUILDLEVE_DIFFICULTY:
      {
        if( !running || difficulty >= it->second.difficulty || slot->sequence != LeveEntry::Active )
          return;
        auto& attempt = it->second;
        auto delta = attempt.difficulty - difficulty;
        attempt.difficulty = static_cast< uint8_t >( difficulty );
        slot->flags = ( slot->flags & ~7u ) | difficulty;
        for( auto& weak : attempt.enemies )
        {
          auto enemy = weak.lock();
          if( !enemy || !enemy->isAlive() || enemy->getLevel() <= delta )
            continue;
          enemy->lowerLeveLevel( static_cast< uint8_t >( enemy->getLevel() - delta ) );
          if( player.hasSpawnedActor( enemy->getId() ) )
          {
            enemy->despawn( player.getAsPlayer() );
            enemy->spawn( player.getAsPlayer() );
          }
        }
        updateObjectives( player, attempt );
        break;
      }
      default:
        return;
    }
    publish( player );
  }

  bool showTrialGuide( Entity::Player& player )
  {
    for( const auto& trial : trials() )
    {
      if( !trial.sequence || trial.directions.empty() || player.getTerritoryTypeId() != trial.territory )
        continue;
      auto quest = player.getQuest( trial.quest );
      if( !quest )
        continue;
      if( quest->getSeq() == trial.sequence )
      {
        // Refresh the journal on a reminder even for an already accepted trial.
        reconcile( player, trial );
        if( player.getLeveJournal().find( trial.id ) )
          publish( player );
        else
          return true; // accept() already reported that the journal is full.
        // In the 3.3 journal UI8AL is a completion flag. Older saves used it
        // as a kill count. The individual target bits preserve those kills.
        const auto count = savedKills( *quest, trial );
        if( trial.id == BentbranchTrial && quest->getUI8AL() )
        {
          quest->setUI8AL( 0 );
          player.updateQuest( *quest );
        }
        reply( player, trial.name + " - " + trial.directions );
        if( count )
          progress( player, trial, count );
        return true;
      }
      if( quest->getSeq() == 255 && !trial.turnIn.empty() )
      {
        reply( player, trial.turnIn );
        return true;
      }
    }
    return false;
  }

  namespace
  {
    bool atTierney( Entity::Player& player )
    {
      auto npc = Common::Service< Data::ExdData >::ref().getRow< Excel::Level >( TierneyActor );
      if( !npc || player.getTerritoryTypeId() != npc->data().TerritoryType )
        return false;
      const auto& row = npc->data();
      return Common::Util::distance( player.getPos(), { row.TransX, row.TransY, row.TransZ } ) <= 10.f;
    }

    // Keep the quest event alive while GuildleveAssignment owns the UI.
    // EventMgr retires the nested handler before resuming the parent scene.
    Event::EventHandlerPtr tierneyScene( Entity::Player& player, uint16_t scene, std::vector< uint32_t > args,
                                         ContinueQuest next )
    {
      auto& events = Common::Service< Manager::EventMgr >::ref();
      auto parent = player.getEvent( BentbranchQuest );
      if( !parent || player.getEvent( TierneyAssignment ) || !atTierney( player ) )
        return nullptr;
      events.eventStart( player, parent->getActorId(), TierneyAssignment, Event::EventHandler::Nest, 0, 0,
        [ parent, next, scene ]( Entity::Player& player, uint64_t )
        {
          if( player.getEvent( BentbranchQuest ) != parent )
            return;
          auto quest = player.getQuest( BentbranchQuest );
          auto& journal = player.getLeveJournal();
          if( quest && ( scene == 3 ? quest->getSeq() == 2 && journal.find( BentbranchTrial ) :
                                    quest->getSeq() == 255 && journal.hasCompleted( BentbranchTrial ) ) )
            next( player );
          Common::Service< Manager::EventMgr >::ref().checkEvent( player, BentbranchQuest );
        } );
      events.playScene( player, TierneyAssignment, scene, HIDE_HOTBAR, std::move( args ) );
      return player.getEvent( TierneyAssignment );
    }
  }

  void offerBentbranch( Entity::Player& player, ContinueQuest next )
  {
    auto& journal = player.getLeveJournal();
    journal.refresh( Common::Util::getTimeSeconds() );
    sendBalance( player );
    auto menu = tierneyScene( player, 3, {}, std::move( next ) );
    if( !menu )
      return;
    menu->setSceneYieldCallback(
      [ seed = static_cast< uint16_t >( Common::Util::getTimeSeconds() ), offered = false ]
      ( Entity::Player& player, uint8_t request, const std::vector< uint32_t >& args ) mutable -> std::vector< uint32_t >
      {
        auto quest = player.getQuest( BentbranchQuest );
        auto trial = definition( BentbranchTrial );
        const bool valid = trial && quest && quest->getSeq() == 1 && atTierney( player ) &&
                           !player.getLeveJournal().find( BentbranchTrial );
        if( request == 0 )
        {
          offered = valid && args.size() == 1 && args.front() == 0;
          if( offered )
            return { 1u << 7, seed, BentbranchTrial << 16 };
          return { 0, 0 };
        }
        if( request != 1 || args.size() != 1 )
          return {};
        if( !offered || !valid || args.front() != BentbranchTrial || !canRegister( player, *trial ) )
          return { args.front(), 0 };
        auto slot = accept( player, *trial );
        if( !slot )
          return { BentbranchTrial, 0 };
        offered = false;
        slot->seed = seed;
        quest->setSeq( 2 );
        player.updateQuest( *quest );
        publish( player );
        return { BentbranchTrial, 1 };
      } );
  }

  void redeemBentbranch( Entity::Player& player, ContinueQuest next )
  {
    auto& journal = player.getLeveJournal();
    if( journal.hasCompleted( BentbranchTrial ) )
    {
      next( player );
      return;
    }
    auto trial = definition( BentbranchTrial );
    auto slot = journal.find( BentbranchTrial );
    if( !trial || !slot || slot->sequence != LeveEntry::Complete || !atTierney( player ) )
      return;
    auto menu = tierneyScene( player, 5, { BentbranchTrial }, std::move( next ) );
    if( !menu )
      return;
    // Scene 5 calls LeveCompleted only after the player selects Complete.
    // A normal scene return also occurs on Decline and must never grant loot.
    menu->setSceneYieldCallback(
      [ trial ]( Entity::Player& player, uint8_t request, const std::vector< uint32_t >& args ) -> std::vector< uint32_t >
      {
        auto& journal = player.getLeveJournal();
        auto slot = journal.find( BentbranchTrial );
        auto quest = player.getQuest( BentbranchQuest );
        if( request != 2 || args.size() != 1 || args[ 0 ] != BentbranchTrial || !atTierney( player ) ||
            !quest || quest->getSeq() != 255 || !slot || slot->sequence != LeveEntry::Complete ||
            journal.hasCompleted( BentbranchTrial ) )
          return { BentbranchTrial, 0 };

        const auto difficulty = slot->flags & 7u;
        const bool fast = quest->getUI8B() == 1;
        const bool penalty = quest->getUI8C() == 1 || slot->clearClass != static_cast< uint8_t >( player.getClass() );
        const auto& rules = OfflineRules::get();
        // The reference +4, fast, over-level clear pays 342+266 EXP and 122+66 gil.
        const auto base = penalty ? trial->exp / 2 : trial->exp;
        const auto exp = base + ( trial->exp * ( 8 * difficulty + ( fast ? 7 : 0 ) ) ) / 100;
        const auto gil = trial->gil + ( trial->gil * ( 10 * difficulty + ( fast ? 14 : 0 ) ) + 50 ) / 100;
        journal.markComplete( trial->id );
        *slot = {};
        publish( player, true );
        Common::Service< Manager::PlayerMgr >::ref().onGainExp( player, OfflineRules::scale( exp, rules.leveExp ) );
        if( auto payout = OfflineRules::scale( gil, rules.leveGil ) )
          player.addCurrency( Common::CurrencyType::Gil, payout );
        return { BentbranchTrial, 1 };
      } );
  }

  bool openAssignment( Entity::Player& player, uint64_t actorId, uint32_t eventId )
  {
    // Tierney is currently the only levemete with repeatable hunts defined.
    if( !Common::isOfflineSession() || eventId != TierneyAssignment ||
        static_cast< uint32_t >( actorId ) != TierneyActor )
      return false;
    auto event = player.getEvent( eventId );
    if( !event || event->getActorId() != actorId || event->getEventType() != Event::EventHandler::Talk )
      return false;
    auto& exd = Common::Service< Data::ExdData >::ref();
    auto npc = exd.getRow< Excel::Level >( TierneyActor );
    auto assignment = exd.getRow< Excel::GuildleveAssignment >( eventId );
    if( !npc || !assignment || player.getTerritoryTypeId() != npc->data().TerritoryType )
      return false;
    const Common::Vector3 position{ npc->data().TransX, npc->data().TransY, npc->data().TransZ };
    const auto quest = assignment->data().UnlockQuest;
    if( !player.isQuestCompleted( quest ) )
    {
      if( !showTrialGuide( player ) )
        reply( player, "Complete Leves of Bentbranch to unlock Tierney's battlecraft leves." );
      return true;
    }
    if( Common::Util::distance( player.getPos(), position ) > 10.f )
    {
      reply( player, "Move closer to Tierney to browse levequests." );
      return true;
    }
    if( attempts.count( player.getId() ) )
    {
      reply( player, "Return to Tierney after ending your active hunt." );
      return true;
    }

    // GuildleveAssignment scene 0 owns the category menu and the list. It
    // yields once per page and again for each Accept, until the player exits.
    auto& events = Common::Service< Manager::EventMgr >::ref();
    events.playScene( player, eventId, 0, HIDE_HOTBAR );
    event->setSceneYieldCallback(
      [ quest, position, territory = player.getTerritoryTypeId(), offered = std::vector< uint32_t >{},
        seed = static_cast< uint16_t >( Common::Util::getTimeSeconds() ) ]
      ( Entity::Player& player, uint8_t request, const std::vector< uint32_t >& args ) mutable -> std::vector< uint32_t >
      {
        auto& journal = player.getLeveJournal();
        const bool present = player.getTerritoryTypeId() == territory &&
          Common::Util::distance( player.getPos(), position ) <= 10.f && player.isQuestCompleted( quest ) &&
          !attempts.count( player.getId() );
        if( request == 0 )
        {
          if( !present || args.size() != 1 )
            return { 0, 0 };
          // The client caches each tab. Empty gathering and crafting pages
          // must not invalidate a previously loaded battlecraft list.
          if( args[ 0 ] != 0 )
          {
            reply( player, "Tierney currently offers battlecraft leves only." );
            if( args[ 0 ] == 0x01000000 || args[ 0 ] == 0x02000000 )
              return { args[ 0 ], 0 };
            return { 0, 0 };
          }
          offered.clear();
          for( const auto& trial : trials() )
            if( !trial.sequence && trial.quest == quest && trial.territory == territory && !journal.find( trial.id ) )
              offered.push_back( trial.id );

          // Count occupies bits 7..15. Each following pair is high ID first.
          std::vector< uint32_t > page( 2 + ( offered.size() + 1 ) / 2 );
          page[ 0 ] = static_cast< uint32_t >( offered.size() ) << 7;
          page[ 1 ] = seed;
          for( size_t i = 0; i < offered.size(); ++i )
            page[ 2 + i / 2 ] |= offered[ i ] << ( i % 2 ? 0 : 16 );
          if( offered.empty() )
            reply( player, "You already have all of Tierney's available hunts in your journal." );
          return page;
        }
        if( request != 1 || args.size() != 1 )
          return {};

        const auto id = args.front();
        auto choice = std::find( offered.begin(), offered.end(), id );
        auto trial = definition( id );
        if( !present || choice == offered.end() || !trial || journal.find( id ) )
          return { id, 0 };
        if( !canRegister( player, *trial ) )
        {
          reply( player, "Use a combat class of level " + std::to_string( trial->level ) + " or higher outside combat." );
          return { id, 0 };
        }
        auto slot = accept( player, *trial );
        if( !slot )
          return { id, 0 };
        slot->seed = seed;
        offered.erase( choice );
        publish( player );
        reply( player, trial->name + " accepted. Choose Initiate in Journal > Levequests at Central Shroud (X 18.8, Y 19.3)." );
        return { id, 1 };
      } );
    return true;
  }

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
        stop( player, *it->second.trial, "Leve stopped." );
      }
      else
      {
        const auto& trial = *it->second.trial;
        progress( player, trial, it->second.defeated );
        const auto now = Common::Util::getTimeMs();
        const auto seconds = it->second.expires > now ? ( it->second.expires - now + 999 ) / 1000 : 0;
        reply( player, std::to_string( seconds / 60 ) + " min " + std::to_string( seconds % 60 ) +
                       " sec remaining. Use !leve cancel to withdraw." );
      }
      return true;
    }

    if( option.empty() && showTrialGuide( player ) )
      return true;
    const bool acceptOnly = option == "accept";
    if( acceptOnly )
      input >> option;
    auto& journal = player.getLeveJournal();
    std::string choices;
    for( const auto& trial : trials() )
    {
      if( trial.territory != player.getTerritoryTypeId() || !eligible( player, trial ) )
        continue;
      choices += " " + std::to_string( trial.id ) + " " + trial.name;
      if( option != std::to_string( trial.id ) )
        continue;

      auto slot = journal.find( trial.id );
      if( !slot || ( !acceptOnly && slot->sequence == LeveEntry::Failed ) )
      {
        if( !canStart( player, trial ) )
        {
          reply( player, "Use a combat class of level " + std::to_string( trial.level ) + " or higher outside combat." );
          return true;
        }
        // A request for directions must never spend an allowance.
        if( !acceptOnly && !trial.sequence && Common::Util::distance( player.getPos(), trial.center ) > StartRadius )
        {
          reply( player, "Travel to Central Shroud (X 18.8, Y 19.3) or use !leve accept " + option + " to accept now." );
          return true;
        }
        if( !slot )
        {
          slot = accept( player, trial );
          if( !slot )
            return true;
          publish( player );
        }
      }
      if( acceptOnly )
        reply( player, "Check the Levequests tab in your journal for " + trial.name + "." );
      else
      {
        if( slot->sequence == LeveEntry::Failed )
          handleJournal( player, Network::ActorControl::RETRY_GUILDLEVE, trial.id, 0 );
        initiate( player, trial, 0, Common::Util::getTimeMs() );
      }
      return true;
    }
    reply( player, choices.empty() ? "No unlocked battle leves here." :
           "Use !leve accept <number> to add a leve to your journal. Each repeatable costs one allowance." + choices );
    return true;
  }

  void leave( Entity::Player& player )
  {
    const auto it = attempts.find( player.getId() );
    if( it == attempts.end() )
      return;

    auto attempt = std::move( it->second );
    attempts.erase( it );
    if( attempt.returnDeadline && player.getEvent( attempt.director.getDirectorId() ) )
      Common::Service< Manager::EventMgr >::ref().eventFinish( player, attempt.director.getDirectorId(), 1 );
    // A cancelled attempt may still be waiting for the client's init reply.
    if( player.getDirectorId() == attempt.director.getDirectorId() )
    {
      attempt.director.sendDirectorClear( player );
      player.setDirectorId( 0 );
      player.setDirectorInitialized( false );
    }
    auto slot = player.getLeveJournal().find( attempt.trial->id );
    if( slot && slot->sequence == LeveEntry::Active )
    {
      slot->sequence = attempt.trial->sequence ? LeveEntry::Accepted : LeveEntry::Failed;
      publish( player );
    }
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

  namespace
  {
    void updatePursuit( Entity::Player& player, Attempt& attempt, Sapphire::Territory& zone, uint64_t now )
    {
      for( size_t i = 0; i < attempt.enemies.size(); ++i )
      {
        auto enemy = attempt.enemies[ i ].lock();
        if( !enemy || !enemy->isAlive() || enemy->hasAction() )
          continue;
        auto target = enemy->hateListGetHighest();
        if( !target || !target->isAlive() )
          continue;
        auto controller = enemy->getController();
        if( !attempt.pursuing && attempt.defeated == 2 && enemy->getHp() * 2 <= enemy->getMaxHp() && controller )
        {
          attempt.pursuing = true;
          updateObjectives( player, attempt );
          if( auto nav = zone.getNaviProvider() )
          {
            const auto& from = enemy->getPos();
            const auto& threat = target->getPos();
            auto angle = std::atan2( from.z - threat.z, from.x - threat.x );
            for( auto turn : { 0.f, 0.8f, -0.8f, 1.57f, -1.57f } )
            {
              auto goal = nav->findNearestPosition( from.x + 14.f * std::cos( angle + turn ), from.y,
                                                    from.z + 14.f * std::sin( angle + turn ) );
              if( Common::Util::distance( goal, attempt.trial->center ) > 30.f ||
                  Common::Util::distance( goal, from ) < 6.f || !nav->isPointReachable( from, goal ) )
                continue;
              controller->pathTo( goal, 1.f, AI::Controller::Controller::PreserveCombat );
              break;
            }
          }
          continue;
        }
        if( controller && controller->getPath().m_active )
          continue;
        auto& next = attempt.nextBreath[ i ];
        if( !next )
          next = now + 1500 + i * 350;
        if( now >= next && Common::Util::distance( enemy->getPos(), target->getPos() ) <= 6.f )
        {
          // Action 318 has the 2.5s, six-yalm frontal Frost Breath omen.
          bool cast = Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *enemy, 318, target->getId(), 0, 80 );
          next = now + ( cast ? 11000 : 1000 );
        }
      }
    }

    void offerReturn( Entity::Player& player, Attempt& attempt, uint64_t tick )
    {
      auto& events = Common::Service< Manager::EventMgr >::ref();
      const auto id = attempt.director.getDirectorId();
      if( attempt.returnDeadline )
      {
        if( tick >= attempt.returnDeadline )
          leave( player );
        return;
      }
      if( player.isOccupiedByEvent() )
      {
        leave( player );
        return;
      }
      // Scene 2 waits for the completion animation and runs a 20s YesNoCount.
      // Release the event even when the response is lost.
      attempt.returnDeadline = tick + 30000;
      events.eventStart( player, player.getId(), id, Event::EventHandler::GameProgress, 0, 0 );
      events.playScene( player, id, 2, NONE, { Success },
        []( Entity::Player& player, const Event::SceneResult& result )
        {
          auto it = attempts.find( player.getId() );
          if( it == attempts.end() || !it->second.returnDeadline || result.eventId != it->second.director.getDirectorId() )
            return;
          auto quest = player.getQuest( BentbranchQuest );
          const bool warp = result.errorCode == Common::EVENT_SCENE_SUCCESS && result.numOfResults == 1 &&
                            result.getResult( 0 ) == 1 && player.isAlive() && !player.isInCombat() &&
                            player.getTerritoryTypeId() == it->second.trial->territory && quest && quest->getSeq() == 255;
          leave( player );
          if( warp )
            Common::Service< Manager::WarpMgr >::ref().requestWarp( player, Common::WARP_TYPE_NORMAL_POS,
                                                                    { 55.005f, -6.f, 42.809f }, 3.14f );
        } );
    }
  }

  void update( Entity::Player& player, uint64_t tick )
  {
    auto& journal = player.getLeveJournal();
    if( journal.lastRefresh && journal.refresh( Common::Util::getTimeSeconds() ) )
      sendBalance( player );
    const auto it = attempts.find( player.getId() );
    if( it != attempts.end() )
    {
      auto& attempt = it->second;
      auto quest = player.getQuest( attempt.trial->quest );
      auto pZone = attempt.zone.lock();
      if( attempt.trial->id == BentbranchTrial && attempt.defeated == attempt.trial->count &&
          quest && quest->getSeq() == 255 && pZone && pZone->getGuId() == player.getTerritoryId() && player.isAlive() )
      {
        offerReturn( player, attempt, tick );
        return;
      }
      if( attempt.startingClass != static_cast< uint8_t >( player.getClass() ) )
        attempt.changedClass = true;
      if( ( attempt.trial->sequence && ( !quest || quest->getSeq() != attempt.trial->sequence ) ) ||
          attempt.defeated >= attempt.trial->count || !pZone || pZone->getGuId() != player.getTerritoryId() ||
          !player.isAlive() )
        leave( player );
      else if( tick >= attempt.expires )
        stop( player, *attempt.trial, "Time is up. The leve has ended.", FailedTimer );
      else if( Common::Util::distance( player.getPos(), attempt.trial->center ) > 60.f )
        stop( player, *attempt.trial, "You left the leve area." );
      else if( attempt.trial->id == BentbranchTrial )
        updatePursuit( player, attempt, *pZone, tick );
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
        updateObjectives( player, attempt );
        reply( player, trial.name + " " + std::to_string( attempt.defeated ) + "/" + std::to_string( trial.count ) );
        if( attempt.defeated == trial.count )
        {
          auto& journal = player.getLeveJournal();
          auto slot = journal.find( trial.id );
          if( !slot || slot->sequence != LeveEntry::Active )
            return;
          journal.markComplete( trial.id );
          Common::Service< Manager::EventMgr >::ref().sendNotice( player, attempt.director.getDirectorId(), GameResult, { Success } );
          *slot = {};
          publish( player, true );
          const auto& rules = OfflineRules::get();
          auto& mgr = Common::Service< Manager::PlayerMgr >::ref();
          mgr.onGainExp( player, OfflineRules::scale( trial.exp, rules.leveExp ) );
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
      ++attempt.defeated;
      const bool complete = attempt.defeated == attempt.trial->count;
      updateObjectives( player, attempt );
      quest->setUI8AL( attempt.trial->id == BentbranchTrial ? static_cast< uint8_t >( complete ) : attempt.defeated );
      if( complete )
      {
        if( attempt.trial->id == BentbranchTrial )
        {
          quest->setUI8B( attempt.expires >= Common::Util::getTimeMs() + attempt.trial->seconds * 750ULL );
          quest->setUI8C( attempt.changedClass || player.getLevel() > attempt.trial->level + attempt.difficulty + 1 );
        }
        quest->setSeq( 255 );
        attempt.director.setDirectorSequence( 254 );
        attempt.director.sendDirectorVars( player );
        Common::Service< Manager::EventMgr >::ref().sendNotice( player, attempt.director.getDirectorId(), GameResult, { Success } );
      }
      player.updateQuest( *quest );
      if( !attempt.trial->directions.empty() )
      {
        progress( player, *attempt.trial, attempt.defeated );
        if( quest->getSeq() == 255 )
          reply( player, attempt.trial->turnIn );
      }
      return;
    }
  }
}
