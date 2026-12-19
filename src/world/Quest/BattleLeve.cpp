#include "BattleLeve.h"

#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Event/EventDefs.h>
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
    };

    std::unordered_map< uint32_t, Attempt > attempts;
    // A withdrawn trial can be restarted explicitly or by re-entering its start area.
    std::unordered_map< uint32_t, const Trial* > withdrawn;
    constexpr float StartRadius = 12.f;
    constexpr uint32_t BentbranchTrial = 546;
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
      if( trial.sequence )
        return true;
      if( !journal.allowances )
      {
        reply( player, "No leve allowances remain." );
        return false;
      }
      --journal.allowances;
      return true;
    }

    LeveEntry* accept( Entity::Player& player, const Trial& trial )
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
      if( !chargeAllowance( player, trial ) )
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
      const bool created = !slot;
      if( !slot )
        slot = accept( player, trial );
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

    bool start( Entity::Player& player, const Trial& trial, uint64_t tick, uint8_t difficulty )
    {
      auto quest = player.getQuest( trial.quest );
      auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( player.getTerritoryId() );
      if( !pZone )
        return false;
      Attempt attempt{ &trial, tick + trial.seconds * 1000ULL, pZone, {} };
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
        auto pEnemy = pZone->createEncounterBNpc( actor, trial.marker, trial.level + difficulty, point );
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
      withdrawn.erase( player.getId() );
      const auto defeated = attempt.defeated;
      attempts.emplace( player.getId(), std::move( attempt ) );
      if( trial.sequence && quest && !trial.directions.empty() )
      {
        reply( player, trial.name + " started. Defeat the remaining trial targets within " +
                       std::to_string( trial.seconds / 60 ) + " minutes." );
        progress( player, trial, defeated );
      }
      return true;
    }

    void stop( Entity::Player& player, const Trial& trial, const char* reason )
    {
      leave( player );
      reply( player, reason );
      if( trial.sequence && !trial.directions.empty() && Common::Util::distance( player.getPos(), trial.center ) <= StartRadius )
      {
        withdrawn[ player.getId() ] = &trial;
        reply( player, "Progress saved. Leave the starting area and return, or use !leve " + std::to_string( trial.id ) + " to retry." );
      }
    }
  }// namespace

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
    if( !start( player, trial, tick, static_cast< uint8_t >( difficulty ) ) )
    {
      reply( player, "Unable to start this leve. It remains in your journal." );
      return false;
    }
    slot->flags = ( slot->flags & ~7u ) | difficulty;
    slot->sequence = LeveEntry::Active;
    publish( player );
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
        if( trial->sequence )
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
        if( running )
          reply( player, "Choose difficulty when initiating this leve." );
        return;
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
        if( reconcile( player, trial ) )
          publish( player );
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
        reply( player, "Use !leve for directions or !leve " + std::to_string( trial.id ) + " near the site to start." );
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

  bool openAssignment( Entity::Player& player, uint64_t actorId, uint32_t eventId )
  {
    // Tierney is currently the only levemete with repeatable hunts defined.
    constexpr uint32_t TierneyAssignment = 393217;
    constexpr uint32_t TierneyActor = 1672782;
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
    withdrawn.erase( player.getId() );
    const auto it = attempts.find( player.getId() );
    if( it == attempts.end() )
      return;

    auto attempt = std::move( it->second );
    attempts.erase( it );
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

  void update( Entity::Player& player, uint64_t tick )
  {
    auto& journal = player.getLeveJournal();
    if( journal.lastRefresh && journal.refresh( Common::Util::getTimeSeconds() ) )
      sendBalance( player );
    const auto it = attempts.find( player.getId() );
    if( it != attempts.end() )
    {
      const auto& attempt = it->second;
      auto quest = player.getQuest( attempt.trial->quest );
      auto pZone = attempt.zone.lock();
      if( ( attempt.trial->sequence && ( !quest || quest->getSeq() != attempt.trial->sequence ) ) ||
          attempt.defeated >= attempt.trial->count || !pZone || pZone->getGuId() != player.getTerritoryId() ||
          !player.isAlive() )
        leave( player );
      else if( tick >= attempt.expires )
        stop( player, *attempt.trial, "Time is up. The leve has ended." );
      else if( Common::Util::distance( player.getPos(), attempt.trial->center ) > 60.f )
        stop( player, *attempt.trial, "You left the leve area." );
      return;
    }

    if( auto paused = withdrawn.find( player.getId() ); paused != withdrawn.end() )
    {
      const auto& trial = *paused->second;
      if( player.getTerritoryTypeId() == trial.territory && player.hasQuest( trial.quest ) &&
          Common::Util::distance( player.getPos(), trial.center ) <= StartRadius )
        return;
      withdrawn.erase( paused );
    }

    for( const auto& trial : trials() )
    {
      if( !trial.sequence || player.getTerritoryTypeId() != trial.territory || Common::Util::distance( player.getPos(), trial.center ) > StartRadius ||
          !canStart( player, trial ) )
        continue;
      auto quest = player.getQuest( trial.quest );
      if( !quest || quest->getSeq() != trial.sequence )
        continue;

      if( auto slot = journal.find( trial.id ); slot && slot->sequence == LeveEntry::Accepted )
        initiate( player, trial, 0, tick );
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
          auto& journal = player.getLeveJournal();
          auto slot = journal.find( trial.id );
          if( !slot || slot->sequence != LeveEntry::Active )
            return;
          journal.markComplete( trial.id );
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
      quest->setUI8AL( attempt.trial->id == BentbranchTrial ? static_cast< uint8_t >( complete ) : attempt.defeated );
      if( complete )
        quest->setSeq( 255 );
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
