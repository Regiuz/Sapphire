#include "FateMgr.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <random>

#include <Actor/Player.h>
#include <Manager/MgrUtil.h>
#include <Manager/PlayerMgr.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/Util/PacketUtil.h>
#include <Util/Util.h>
#include <xiv_offline/OfflineParty.h>

using namespace Sapphire;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::Util::Packet;

namespace Sapphire::World::Manager
{
  FateMgr::FateMgr( Sapphire::Territory& territory ) : m_territory( territory )
  {
    const auto folder = "fates/" + territory.getInternalName() + "/";
    for( const auto& file : std::filesystem::directory_iterator( "data/encounterTimelines/" + folder ) )
    {
      if( file.path().extension() != ".json" )
        continue;

      try
      {
        std::ifstream input( file.path() );
        const auto data = nlohmann::json::parse( input );
        Fate fate{};
        fate.definition = Encounter::EncounterDefinition::parse( data, folder + file.path().stem().string() );
        const auto& config = data.at( "fate" );
        fate.syncLevel = config.at( "syncLevel" ).get< uint8_t >();
        fate.enabled = config.value( "enabled", true );
        fate.startLayout = config.value( "startLayout", 0u );
        fate.duration = config.at( "duration" ).get< uint32_t >();
        fate.cooldown = config.at( "cooldown" ).get< uint32_t >();
        fate.exp = config.at( "exp" ).get< uint32_t >();
        fate.gil = config.at( "gil" ).get< uint32_t >();
        fate.seals = config.at( "seals" ).get< uint32_t >();
        const auto& objective = data.at( "completion" );
        fate.goal = objective.at( "count" ).get< uint32_t >();
        fate.bossLayout = objective.value( "targetLayout", 0u );
        fate.protectLayout = objective.value( "protectLayout", 0u );
        const auto id = fate.definition.fateId;
        if( !id || !m_fates.emplace( id, std::move( fate ) ).second )
          throw std::invalid_argument( "Missing or duplicate FATE id" );
        for( const auto& actor : m_fates.at( id ).definition.participants )
          if( actor.reserveLayout )
            m_territory.reserveBNpcLayout( actor.layoutId );
      } catch( const std::exception& e )
      {
        Logger::error( "Cannot load FATE {}: {}", file.path().string(), e.what() );
      }
    }
    Logger::info( "Loaded {} FATEs for {}", m_fates.size(), territory.getInternalName() );
  }

  bool FateMgr::inRange( const Fate& fate, const Entity::Player& player )
  {
    const auto& pos = player.getPos();
    const auto& center = fate.definition.position;
    const auto& bounds = fate.definition.position2;
    return std::abs( pos.y - center.y ) <= bounds.y && std::hypot( pos.x - center.x, pos.z - center.z ) <= bounds.x;
  }

  bool FateMgr::eligible( const Fate& fate, uint64_t time ) const
  {
    if( !fate.enabled || fate.pEncounter || time < fate.nextStart )
      return false;
    const auto& center = fate.definition.position;
    for( const auto& [ id, other ] : m_fates )
    {
      if( !other.pEncounter )
        continue;
      const auto& pos = other.definition.position;
      if( std::hypot( pos.x - center.x, pos.z - center.z ) <= fate.definition.position2.x + other.definition.position2.x )
        return false;
    }
    return true;
  }

  void FateMgr::activate( Fate& fate, uint64_t time )
  {
    auto pEncounter = std::make_shared< Encounter::Encounter >( m_territory.shared_from_this(), nullptr, fate.definition );
    pEncounter->init();
    fate.pEncounter = std::move( pEncounter );
    fate.started = time;
    fate.startEpoch = 0;
    fate.status = Common::FateStatus::Preparing;
    fate.finished = 0;
    fate.failed = false;
    fate.progress = 0;
    fate.kills = 0;
    if( !fate.startLayout )
      start( fate, time );
  }

  void FateMgr::start( Fate& fate, uint64_t time )
  {
    if( fate.status != Common::FateStatus::Preparing )
      return;

    fate.started = time;
    fate.startEpoch = Common::Util::getTimeSeconds();
    fate.status = Common::FateStatus::Active;
    fate.pEncounter->update( time );
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      if( fate.initialized.count( id ) )
        sendContext( fate, *pPlayer );
  }

  void FateMgr::update( uint64_t time )
  {
    if( time < m_nextUpdate )
      return;
    m_nextUpdate = time + 250;
    const auto& players = m_territory.getPlayers();
    if( players.empty() )
      return;

    size_t active = 0;
    for( auto& [ id, fate ] : m_fates )
    {
      if( !fate.pEncounter )
        continue;
      if( fate.finished )
      {
        if( time >= fate.finished + 5000 )
          remove( fate );
        continue;
      }

      if( fate.failed || fate.kills >= fate.goal || time >= fate.started + fate.duration * 1000ULL )
      {
        finish( fate, time, !fate.failed && fate.kills >= fate.goal );
        continue;
      }

      ++active;
      if( fate.status == Common::FateStatus::Preparing )
      {
        for( const auto& [ playerId, pPlayer ] : players )
        {
          updatePlayer( fate, *pPlayer );
          if( fate.initialized.count( playerId ) && pPlayer->isAlive() && inRange( fate, *pPlayer ) )
          {
            start( fate, time );
            break;
          }
        }
        continue;
      }

      fate.pEncounter->update( time );
      if( fate.bossLayout )
      {
        if( auto pBoss = fate.pEncounter->getBNpc( fate.bossLayout ); pBoss && pBoss->isAlive() )
        {
          const auto progress = static_cast< uint8_t >( 100 - std::clamp( pBoss->getHpPercent(), 1u, 100u ) );
          if( progress != fate.progress )
          {
            fate.progress = progress;
            for( const auto& [ playerId, pPlayer ] : players )
              if( fate.initialized.count( playerId ) )
                sendActorControlSelf( *pPlayer, playerId, SetFateProgress, id, progress );
          }
        }
      }
      for( const auto& [ playerId, pPlayer ] : players )
        updatePlayer( fate, *pPlayer );
    }

    if( time < m_nextRoll || active >= 4 )
      return;
    m_nextRoll = time + 20000;
    std::vector< Fate* > candidates;
    std::vector< Fate* > nearbyLevels;
    for( auto& [ id, fate ] : m_fates )
    {
      if( !eligible( fate, time ) )
        continue;
      candidates.push_back( &fate );
      if( !active && std::any_of( players.begin(), players.end(), [ & ]( const auto& entry ) {
            const auto level = entry.second->getLevel();
            return fate.definition.fateLevel <= level + 5 && level <= fate.syncLevel;
          } ) )
        nearbyLevels.push_back( &fate );
    }
    if( !nearbyLevels.empty() )
      candidates.swap( nearbyLevels );
    if( candidates.empty() )
      return;

    static thread_local std::mt19937 rng{ std::random_device{}() };
    auto& fate = *candidates[ std::uniform_int_distribution< size_t >( 0, candidates.size() - 1 )( rng ) ];
    try
    {
      activate( fate, time );
    } catch( const std::exception& e )
    {
      remove( fate );
      fate.nextStart = time + fate.cooldown * 1000ULL;
      Logger::error( "Cannot start FATE {}: {}", fate.definition.key, e.what() );
      return;
    }
    for( const auto& [ playerId, pPlayer ] : players )
      updatePlayer( fate, *pPlayer );
  }

  void FateMgr::sendContext( const Fate& fate, Entity::Player& player ) const
  {
    const auto id = fate.definition.fateId;
    const auto& center = fate.definition.position;
    const auto& bounds = fate.definition.position2;
    auto pRange = makeZonePacket< FFXIVIpcFateActiveRange >( player.getId() );
    auto& range = pRange->data();
    range = {};
    range.fateId = id;
    range.actorId = Common::INVALID_GAME_OBJECT_ID;
    range.radius = static_cast< uint16_t >( std::lround( bounds.x * 100 ) );
    range.height = static_cast< uint16_t >( std::lround( bounds.y * 100 ) );
    range.position[ 0 ] = std::lround( center.x * 100 );
    range.position[ 1 ] = std::lround( center.y * 100 );
    range.position[ 2 ] = std::lround( center.z * 100 );
    server().queueForPlayer( player.getCharacterId(), pRange );

    auto pTime = makeZonePacket< FFXIVIpcFateSyncLimitTime >( player.getId() );
    pTime->data() = {};
    pTime->data().fateId = id;
    pTime->data().start = fate.startEpoch;
    pTime->data().duration = fate.startEpoch ? fate.duration : 0;
    server().queueForPlayer( player.getCharacterId(), pTime );

    auto pContext = makeZonePacket< FFXIVIpcFateContextWork >( player.getId() );
    pContext->data() = {};
    pContext->data().fateId = id;
    pContext->data().progress = fate.progress;
    server().queueForPlayer( player.getCharacterId(), pContext );
    sendActorControlSelf( player, player.getId(), SetFateState, id, static_cast< uint8_t >( fate.status ) );
    sendActorControlSelf( player, player.getId(), SetFateProgress, id, fate.progress );
  }

  void FateMgr::handleCommand( Entity::Player& player, uint16_t command, uint32_t id, uint32_t value )
  {
    if( !id || id > UINT16_MAX )
      return;
    auto it = m_fates.find( static_cast< uint16_t >( id ) );
    if( it == m_fates.end() )
      return;

    auto& fate = it->second;
    if( !fate.pEncounter || fate.finished || !fate.announced.count( player.getId() ) )
      return;
    if( command == PacketCommand::FATE_INIT_RETURN || command == PacketCommand::FATE_SYNC_CONTEXT_WORK )
    {
      fate.initialized.insert( player.getId() );
      sendContext( fate, player );
      updatePlayer( fate, player );
    }
    else if( command == PacketCommand::FATE_START && fate.status == Common::FateStatus::Preparing &&
             fate.initialized.count( player.getId() ) && player.isAlive() )
    {
      auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
      if( pNpc && pNpc->getId() == value && pNpc->isAlive() && Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
        start( fate, Common::Util::getTimeMs() );
    }
    else if( command == PacketCommand::FATE_LEVEL_SYNC && fate.initialized.count( player.getId() ) )
    {
      if( value == 1 && inRange( fate, player ) && player.getLevel() > fate.syncLevel && !player.getLevelSync() && !player.getFateId() )
        setParticipation( player, it->first, fate.syncLevel );
      else if( !value && player.getFateId() == id && fate.synced.count( player.getId() ) )
        setParticipation( player, 0, 0 );
    }
  }

  void FateMgr::updatePlayer( Fate& fate, Entity::Player& player )
  {
    if( !player.isLoadingComplete() || OfflineParty::isCompanion( player.getId() ) )
      return;
    const auto id = fate.definition.fateId;
    if( fate.announced.insert( player.getId() ).second )
      sendActorControlSelf( player, player.getId(), CreateFate, id );
    if( !fate.initialized.count( player.getId() ) )
      return;

    if( player.getFateId() == id )
    {
      if( !inRange( fate, player ) || player.getEffectiveLevel() > fate.syncLevel )
        setParticipation( player, 0, 0 );
    }
    else if( !player.getFateId() && player.getLevel() <= fate.syncLevel && inRange( fate, player ) )
      setParticipation( player, id, 0 );
  }

  void FateMgr::setParticipation( Entity::Player& player, uint16_t id, uint8_t syncLevel )
  {
    const auto previous = player.getFateId();
    if( previous == id )
      return;

    bool changeSync = false;
    if( previous )
    {
      auto& fate = m_fates.at( previous );
      changeSync = fate.synced.erase( player.getId() ) && player.getLevelSync() == fate.syncLevel;
      for( const auto& [ entityId, pNpc ] : m_territory.getBNpcs() )
      {
        if( pNpc->getFateId() != previous )
          continue;
        for( const auto& pTarget : pNpc->getHateList() )
        {
          auto pMember = pTarget->getAsPlayer();
          if( pMember && ( pMember->getId() == player.getId() ||
                           ( player.getPartyId() && OfflineParty::isCompanion( pMember->getId() ) && pMember->getPartyId() == player.getPartyId() ) ) )
            pNpc->hateListRemove( pTarget );
        }
      }
    }
    player.setFateId( id );
    if( syncLevel )
    {
      m_fates.at( id ).synced.insert( player.getId() );
      changeSync = true;
    }
    if( changeSync )
    {
      player.setLevelSync( syncLevel );
      player.calculateStats();
      sendActorControlSelf( player, player.getId(), SetLevelSync, syncLevel, player.getId() );
      sendBaseParams( player );
      sendStatusUpdate( player );
      sendHudParam( player );
    }
    OfflineParty::syncLevels( player );
  }

  void FateMgr::onDeath( Entity::BNpc& npc )
  {
    auto it = m_fates.find( npc.getFateId() );
    if( it == m_fates.end() )
      return;
    auto& fate = it->second;
    if( !fate.pEncounter || fate.finished || fate.failed || fate.kills >= fate.goal )
      return;
    if( fate.protectLayout && npc.getLayoutId() == fate.protectLayout )
    {
      fate.failed = true;
      return;
    }
    if( npc.getBNpcType() == Common::BNpcType::Friendly || ( fate.bossLayout && npc.getLayoutId() != fate.bossLayout ) )
      return;

    if( fate.status != Common::FateStatus::Active )
      return;
    fate.pEncounter->onParticipantDefeated( npc );
    ++fate.kills;
    fate.progress = static_cast< uint8_t >( 100ULL * fate.kills / fate.goal );
    const auto targets = npc.getHateList();
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( !fate.initialized.count( id ) )
        continue;
      sendActorControlSelf( *pPlayer, id, SetFateProgress, it->first, fate.progress );
      if( pPlayer->getFateId() != it->first || !inRange( fate, *pPlayer ) )
        continue;
      for( const auto& pTarget : targets )
      {
        auto pMember = pTarget->getAsPlayer();
        if( pMember && pMember->getFateId() == it->first &&
            ( pMember == pPlayer || ( pPlayer->getPartyId() && pMember->getPartyId() == pPlayer->getPartyId() ) ) )
        {
          ++fate.credit[ id ];
          break;
        }
      }
    }
  }

  void FateMgr::reward( const Fate& fate, Entity::Player& player, uint32_t credit )
  {
    if( !credit )
      return;

    // The client indexes its results as gold, silver and bronze, starting at zero.
    const uint8_t rank = credit * 2ULL >= fate.goal ? 0 : credit * 4ULL >= fate.goal ? 1
                                                                                     : 2;
    const auto scale = [ rank ]( uint32_t amount ) {
      const auto percent = rank == 0 ? 100u : rank == 1 ? 60u
                                                        : 30u;
      return static_cast< uint32_t >( static_cast< uint64_t >( amount ) * percent / 100 );
    };
    auto pPacket = makeZonePacket< FFXIVIpcFateReward >( player.getId() );
    auto& result = pPacket->data();
    result = {};
    result.fateId = fate.definition.fateId;
    result.flags = 1;
    result.rank = rank;
    const auto exp = scale( fate.exp );
    result.exp = playerMgr().onGainExp( player, exp );
    OfflineParty::creditFate( player, exp );
    auto award = [ & ]( Common::CurrencyType type, uint32_t amount ) -> uint32_t {
      if( !amount )
        return 0;
      const auto before = player.getCurrency( type );
      player.addCurrency( type, amount );
      return player.getCurrency( type ) - before;
    };
    result.gil = award( Common::CurrencyType::Gil, scale( fate.gil ) );
    const auto gc = player.getGc();
    if( gc >= 1 && gc <= 3 )
    {
      static const Common::CurrencyType seals[] = { Common::CurrencyType::StormSeal, Common::CurrencyType::SerpentSeal, Common::CurrencyType::FlameSeal };
      result.seals = award( seals[ gc - 1 ], scale( fate.seals ) );
    }
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  void FateMgr::finish( Fate& fate, uint64_t time, bool success )
  {
    if( fate.finished )
      return;
    fate.finished = time;
    fate.nextStart = time + fate.cooldown * 1000ULL;
    fate.status = success ? Common::FateStatus::Completed : Common::FateStatus::Inactive;
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( fate.initialized.count( id ) )
        sendActorControlSelf( *pPlayer, id, SetFateState, fate.definition.fateId, static_cast< uint8_t >( fate.status ) );
      if( pPlayer->getFateId() != fate.definition.fateId )
        continue;
      if( success && inRange( fate, *pPlayer ) )
        reward( fate, *pPlayer, fate.credit[ id ] );
      setParticipation( *pPlayer, 0, 0 );
    }
    fate.pEncounter->removeBNpcs( true );
  }

  void FateMgr::remove( Fate& fate )
  {
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      if( fate.announced.count( id ) )
        sendActorControlSelf( *pPlayer, id, RemoveFate, fate.definition.fateId );
    fate.pEncounter.reset();
    fate.status = Common::FateStatus::Inactive;
    fate.announced.clear();
    fate.initialized.clear();
    fate.synced.clear();
    fate.credit.clear();
  }

  void FateMgr::leave( Entity::Player& player )
  {
    setParticipation( player, 0, 0 );
    for( auto& [ id, fate ] : m_fates )
    {
      fate.announced.erase( player.getId() );
      fate.initialized.erase( player.getId() );
      fate.credit.erase( player.getId() );
      if( fate.pEncounter && m_territory.getPlayers().size() == 1 )
        remove( fate );
    }
    if( m_territory.getPlayers().size() == 1 )
      m_nextRoll = 0;
  }

  bool FateMgr::smokeTest( Sapphire::Territory& territory )
  {
    auto pMgr = territory.getFateMgr();
    if( !pMgr || pMgr->m_fates.size() != 22 || !territory.getPlayers().empty() )
    {
      Logger::error( "Expected 22 Central Shroud FATEs in an empty zone" );
      return false;
    }

    auto pPlayer = Entity::make_Player();
    pPlayer->setId( 0x10000123 );
    pPlayer->setTerritoryId( territory.getGuId() );
    const auto now = Common::Util::getTimeMs();
    const auto baseline = territory.getBNpcs().size();
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      Logger::debug( "Testing FATE {} ({})", id, fate.definition.name );
      pMgr->activate( fate, now );
      auto actors = [ & ] {
        std::vector< Entity::BNpcPtr > result;
        for( const auto& [ entityId, pNpc ] : territory.getBNpcs() )
          if( pNpc->getFateId() == id )
            result.push_back( pNpc );
        return result;
      };
      if( fate.startLayout )
      {
        if( fate.status != Common::FateStatus::Preparing || fate.startEpoch || actors().size() != 1 ||
            !fate.pEncounter->getBNpc( fate.startLayout ) )
          return false;
        pMgr->start( fate, now + 100 );
        if( fate.status != Common::FateStatus::Active || fate.started != now + 100 )
          return false;
      }
      auto spawned = actors();
      if( spawned.empty() || pMgr->eligible( fate, now ) )
        return false;
      for( auto& pNpc : spawned )
      {
        pPlayer->setPos( pNpc->getPos(), false );
        if( ( pNpc->getBNpcType() != Common::BNpcType::Friendly && !inRange( fate, *pPlayer ) ) ||
            pPlayer->canInteractWithFate( *pNpc ) )
          return false;
        pPlayer->setFateId( id );
        if( !pNpc->canInteractWithFate( *pPlayer ) )
          return false;
        pPlayer->setFateId( 0 );
      }
      if( fate.protectLayout )
      {
        auto pGuard = fate.pEncounter->getBNpc( fate.protectLayout );
        auto pBoss = fate.pEncounter->getBNpc( fate.bossLayout );
        if( !pGuard || !pBoss || !pBoss->hateListHasActor( pGuard ) )
          return false;
        pMgr->onDeath( *pGuard );
        if( !fate.failed || fate.progress )
          return false;
        pMgr->finish( fate, now + 1, false );
        pMgr->remove( fate );
        pMgr->activate( fate, now + 2 );
        pMgr->start( fate, now + 3 );
      }
      if( id == 142 )
      {
        const uint32_t bases[] = { 488, 601, 602 };
        const uint32_t counts[] = { 1, 3, 9 };
        const uint32_t hp[] = { 1476, 738, 181 };
        for( uint32_t generation = 0; generation < 3; ++generation )
        {
          const auto wave = actors();
          if( wave.size() != counts[ generation ] )
            return false;
          for( const auto& pNpc : wave )
          {
            if( pNpc->getBNpcBaseId() != bases[ generation ] || pNpc->getMaxHp() != hp[ generation ] ||
                ( generation && pNpc->getLayoutId() != 3852622 ) )
              return false;
            pMgr->onDeath( *pNpc );
            territory.removeActor( pNpc );
            if( fate.progress != fate.kills * 100 / 13 )
              return false;
          }
        }
        if( !actors().empty() || fate.kills != 13 )
          return false;
        Logger::info( "Lou Carcolh split waves and 13-step progress passed" );
      }
      else if( !fate.bossLayout )
      {
        fate.pEncounter->update( now + 30000 );
        const auto cap = actors().size();
        fate.pEncounter->update( now + 60000 );
        if( actors().size() != cap || cap < 2 )
          return false;
        auto enemy = std::find_if( spawned.begin(), spawned.end(), []( const auto& pNpc ) {
          return pNpc->getBNpcType() == Common::BNpcType::Enemy;
        } );
        if( enemy == spawned.end() )
          return false;
        pMgr->onDeath( **enemy );
        territory.removeActor( *enemy );
        fate.pEncounter->update( now + 90000 );
        if( !fate.progress || actors().size() != cap )
          return false;
      }

      for( uint32_t wave = 0; wave < fate.goal && fate.kills < fate.goal; ++wave )
      {
        for( auto& pNpc : actors() )
        {
          if( pNpc->getBNpcType() == Common::BNpcType::Friendly )
            continue;
          pMgr->onDeath( *pNpc );
          if( !fate.bossLayout )
            territory.removeActor( pNpc );
        }
        fate.pEncounter->update( now + 120000 + wave * 30000 );
      }
      if( fate.progress != 100 || fate.kills != fate.goal || fate.failed )
        return false;
      pMgr->finish( fate, now + 300000, true );
      pMgr->remove( fate );
      if( pMgr->eligible( fate, now + 300001 ) || pMgr->eligible( fate, fate.nextStart ) != fate.enabled ||
          territory.getBNpcs().size() != baseline )
        return false;
      fate.nextStart = 0;
    }
    Logger::info( "Central Shroud FATE timeline smoke tests passed" );

    // Simulate the client handshake and one kill without writing currency to a character database.
    auto& boss = pMgr->m_fates.at( 123 );
    const auto gil = boss.gil;
    const auto seals = boss.seals;
    boss.gil = 0;
    boss.seals = 0;
    pPlayer->setTerritoryTypeId( territory.getTerritoryTypeId() );
    pPlayer->initInventory();
    pPlayer->setClassJob( Common::ClassJob::Gladiator );
    pPlayer->setLevel( 20 );
    pPlayer->setLookAt( Common::CharaLook::Tribe, 1 );
    pPlayer->setCurrentExp( 0 );
    pPlayer->setLoadingComplete( true );
    pPlayer->setPos( boss.definition.position, false );
    territory.pushActor( pPlayer );
    pMgr->m_nextRoll = now + 600000;
    pMgr->activate( boss, now );
    pMgr->update( now );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 123, 0 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    if( pPlayer->getFateId() != 123 || pPlayer->getEffectiveLevel() != boss.syncLevel )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 0 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    auto pBoss = boss.pEncounter->getBNpc( boss.bossLayout );
    pBoss->hateListAdd( pPlayer, 1 );
    pBoss->setHp( ( pBoss->getMaxHp() + 1 ) / 2 );
    pMgr->update( now + 500 );
    if( boss.progress != 50 )
      return false;
    pMgr->onDeath( *pBoss );
    pMgr->update( now + 1000 );
    pMgr->update( now + 1500 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() || pPlayer->getCurrentExp() != boss.exp )
      return false;
    pMgr->update( now + 7000 );
    boss.gil = gil;
    boss.seals = seals;
    if( boss.pEncounter || !boss.announced.empty() || !boss.credit.empty() )
      return false;
    Logger::info( "FATE registration, sync, boss progress and single EXP payout passed" );

    auto& training = pMgr->m_fates.at( 136 );
    pMgr->activate( training, now + 7100 );
    auto pRecruit = training.pEncounter->getBNpc( training.startLayout );
    pPlayer->setPos( pRecruit->getPos(), false );
    pPlayer->resetHp();
    pMgr->updatePlayer( training, *pPlayer );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 136, 0 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_START, 136, 0 );
    if( training.status != Common::FateStatus::Preparing )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_START, 136, pRecruit->getId() );
    if( training.status != Common::FateStatus::Active || !training.pEncounter->getBNpc( training.bossLayout ) )
      return false;
    pMgr->finish( training, now + 7200, false );
    pMgr->remove( training );
    training.nextStart = 0;
    Logger::info( "FATE recruit interaction and boss activation passed" );

    // Advance the actual scheduler through a full rotation, timeout and last-player exit.
    pMgr->m_nextRoll = 0;
    for( uint32_t step = 0; step < 4; ++step )
      pMgr->update( now + 10000 + step * 20000 );
    std::vector< Fate* > active;
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      if( !fate.pEncounter )
        continue;
      const auto& center = fate.definition.position;
      for( const auto* pOther : active )
      {
        const auto& other = pOther->definition.position;
        if( std::hypot( center.x - other.x, center.z - other.z ) <= fate.definition.position2.x + pOther->definition.position2.x )
          return false;
      }
      active.push_back( &fate );
    }
    if( active.size() != 4 )
      return false;
    auto& first = *active.front();
    pPlayer->setLevel( 1 );
    pPlayer->setPos( first.definition.position, false );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_SYNC_CONTEXT_WORK, first.definition.fateId, 0 );
    if( pPlayer->getFateId() != first.definition.fateId )
      return false;
    pPlayer->setPos( first.definition.position.x, first.definition.position.y + first.definition.position2.y + 1.f,
                     first.definition.position.z, false );
    pMgr->update( now + 80000 );
    if( pPlayer->getFateId() )
      return false;
    pMgr->m_nextRoll = now + 1100000;
    pMgr->update( now + 1000000 );
    for( const auto* pFate : active )
      if( !pFate->finished || pFate->status != Common::FateStatus::Inactive )
        return false;
    territory.removeActor( pPlayer );
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      if( fate.pEncounter || !fate.announced.empty() || !fate.initialized.empty() )
        return false;
      fate.nextStart = 0;
    }
    pMgr->m_nextUpdate = 0;
    if( territory.getBNpcs().size() != baseline )
      return false;
    Logger::info( "FATE rotation, range exit, timeout and zone cleanup passed" );
    return true;
  }
}// namespace Sapphire::World::Manager
