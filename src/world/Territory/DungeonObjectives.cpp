#include "Dungeon.h"
#include "InstanceContent.h"

#include <Actor/BNpc.h>
#include <DatCategories/InstanceObject.h>
#include <Manager/MgrUtil.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <WorldServer.h>
#include <Action/Action.h>
#include <Action/ActionResultBuilder.h>
#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <AI/Controller/Controller.h>
#include <Encounter/Encounter.h>
#include <Manager/ActionMgr.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/UtilMath.h>
#include <xiv_offline/OfflineMode.h>
#include <xiv_offline/OfflineParty.h>

#include <algorithm>
#include <array>

namespace Sapphire::World
{
  namespace
  {
    // Brayflox has five permanent checkmarks. The key is shared and consumed
    // by opening the headgate, while the meeting stays checked for the run.
    enum LongstopObjective : uint8_t { Ally = 1, Runstop = 2, Mudstop = 4, Heart = 8, Aiatar = 16 };
    // Whistle, Bang Toss and takeoff have scripted effects. Emit the action
    // packet directly so the combat handler doesn't reject a zero-potency cast.
    void playLongstopAction( InstanceContent& area, const Entity::BNpcPtr& source,
                             uint32_t action, const Entity::BNpcPtr& target )
    {
      Action::ActionResultBuilder result( source, action, 1.f, area.getNextActionResultId(), 0 );
      result.setMainTarget( target->getId() );
      result.sendActionResults( { target } );
    }

    void goblinYell( InstanceContent& area, Entity::BNpc& speaker, uint32_t row )
    {
      for( const auto& [ id, player ] : area.getPlayers() )
      {
        auto packet = Network::Packets::makeZonePacket< Network::Packets::WorldPackets::Server::FFXIVIpcNpcYell >( player->getId() );
        packet->data().ActorId = speaker.getId();
        packet->data().UnknownId = speaker.getBNpcNameId();
        packet->data().NpcYellRowId = row;
        Manager::server().queueForPlayer( player->getCharacterId(), packet );
      }
    }

    constexpr uint32_t Doom = 210;
    constexpr uint32_t DamageUp = 61;
    constexpr std::array< const char*, 6 > BlueFlames{
      "Blueflame", "Blueflame_1", "Blueflame_2", "HoundFire0", "HoundFire1", "HoundFire2"
    };
    // Haukke's tiny keys are spendable. The next director byte holds
    // permanent objective bits, independent of doors and shortcut checkpoints.
    enum ManorVar : uint8_t { TinyKeys = 0, ManorObjectives = 1 };
    enum ManorObjective : uint8_t { GreenKey = 1, YellowKey = 2, BloodyParchment = 4, Amandine = 8 };
    constexpr std::array< const char*, 4 > Lamps{ "Voidlamp", "Voidlamp_1", "Voidlamp_2", "Voidlamp_3" };

    void setLamp( Entity::EventObject& lamp, bool lit )
    {
      lamp.setAnimation( lit ? 6 : 12 );
      lamp.setHidden( !lit );
    }

    std::set< Entity::GameObjectPtr > dungeonParty( InstanceContent& area )
    {
      std::set< Entity::GameObjectPtr > targets;
      for( const auto& [ id, player ] : area.getPlayers() )
      {
        targets.insert( player );
        OfflineParty::addActionTargets( *player, targets, false, false );
      }
      return targets;
    }
    constexpr std::array< const char*, 3 > Tiles{ "PurificationWest", "PurificationSouth", "PurificationEast" };
    constexpr std::array< const char*, 3 > JurorPanels{ "JurorWest", "JurorSouth", "JurorNorth" };
    constexpr std::array< const char*, 4 > Verges{ "VergeNW", "VergeNE", "VergeSW", "VergeSE" };

    struct Plate
    {
      const char* fight;
      const char* panel;
      uint32_t head;
      const char* sideDoor;
    };
    constexpr Plate Plates[] = {
      { "FirstSeal", "FirstPanel", 4002765, nullptr },
      { "FruitSeal", "FruitPanel", 4002776, "Sealeddoor_1" },
      { "FlameSeal", "FlamePanel", 4002777, "Sealeddoor_2" },
      { "WealthSeal", "WealthPanel", 4002824, nullptr },
      { "AetherSeal", "AetherPanel", 4002827, nullptr }
    };

    struct Relic
    {
      const char* name;
      const char* pedestal;
      const char* door;
    };
    constexpr Relic Relics[] = {
      { "TheHelmofMight", "Stonepedestal_3", "DoortotheVaultofSteel" },
      { "TheGemofAffluence", "Stonepedestal_2", "DoortotheVaultofWealth" },
      { "TheFlameofMagic", "Stonepedestal", "DoortotheVaultofAether" },
      { "TheFruitofKnowledge", "Stonepedestal_1", "DoortotheVaultofSecrets" }
    };

    bool onPanel( const Common::Vector3& actor, const Common::Vector3& panel, float radius = 3.f )
    {
      auto delta = actor - panel;
      return std::abs( delta.y ) < 5.f && delta.x * delta.x + delta.z * delta.z <= radius * radius;
    }
  }

  void Dungeon::openGate( const std::string& name )
  {
    auto gate = m_instance.getEObjByName( name );
    gate->setBarrier( false );
    m_completed.insert( name );
  }

  void Dungeon::meetPathfinder( Entity::Player& player )
  {
    if( m_instance.getInstanceContentId() != 8 || m_instance.getState() != InstanceContentState::DutyInProgress ||
        !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() ||
        !player.isAlive() || !isCurrentObjective( "RunstopHeadgate" ) ||
        Common::Util::distance( player.getPos(), { 20.643f, 7.106f, 27.791f } ) > 7.f )
      return;

    if( m_instance.getDirectorVar( 0 ) & Ally )
      return;
    m_instance.setVar( 0, Ally );
    Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "You obtain a Runstop Headgate key." );
  }

  void Dungeon::initObjectives()
  {
    if( m_instance.getInstanceContentId() == 8 )
    {
      for( const auto* name : { "RunstopHeadgate", "RunstopGutgate", "RunstopBackgate", "LongstopHeadgate", "LongstopGutgate" } )
      {
        auto gate = m_instance.getEObjByName( name );
        gate->setHideMask( 7 );
        gate->setBarrier( true );
      }
    }
    if( m_instance.getInstanceContentId() == 6 )
    {
      for( auto name : Lamps )
        setLamp( *m_instance.getEObjByName( name ), false );
      for( int i = 0; i <= 6; ++i )
        m_instance.getEObjByName( i ? "Tinykey_" + std::to_string( i ) : "Tinykey" )->setHidden( false );
      // Layout 3633144 has no interaction handler in the 3.3 EObj sheet.
      for( int i = 0; i <= 7; ++i )
      {
        auto door = m_instance.getEObjByName( i ? "Lockeddoor_" + std::to_string( i ) : "Lockeddoor" );
      door->setBarrier( i != 3 );
      }
      m_instance.getEObjByName( "Sealedbarrier" )->setAnimation( 6 );
    }
    if( m_instance.getInstanceContentId() != 9 )
      return;

    for( const auto& relic : Relics )
    {
      auto door = m_instance.getEObjByName( relic.door );
      door->setBarrier( true );
      m_instance.getEObjByName( relic.name )->setHidden( false );
      m_instance.getEObjByName( relic.pedestal )->setHidden( false );
    }
    for( auto name : { "Sealeddoor_1", "Sealeddoor_2", "RewardDoor" } )
    {
      auto door = m_instance.getEObjByName( name );
      door->setBarrier( true );
    }
    for( auto name : Tiles )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : JurorPanels )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : Verges )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : { "Leftpan", "Rightpan" } )
      m_instance.getEObjByName( name )->setHidden( false );
    for( auto name : { "Leftpan_1", "Rightpan_1", "unknown_5", "unknown_6" } )
      m_instance.getEObjByName( name )->setHidden( true );
  }

  void Dungeon::applyDoom( Entity::CharaPtr source, Entity::CharaPtr target )
  {
    if( m_instance.getInstanceContentId() != 9 || !source || !target || !target->isPlayer() ||
        !target->isAlive() || target->getTerritoryId() != m_instance.getGuId() )
      return;
    if( !m_doomDeadline )
    {
      m_doomDeadline = m_tickCount + 12000;
      auto tile = m_instance.getEObjByName( Tiles[ m_tile ] );
      tile->setHidden( false );
      tile->setState( 5 );
      m_partyDestination = tile->getPos();
    }
    if( target->hasStatusEffect( Doom ) )
      return;
    // Keep the icon through the last server tick so we can resolve death or cleansing once.
    target->addStatusEffect( StatusEffect::make_StatusEffect( Doom, source, target, 13000, 3000 ) );
    m_doomed.push_back( target );
  }

  void Dungeon::updateDoom( uint64_t now )
  {
    auto tile = m_instance.getEObjByName( Tiles[ m_tile ] );
    auto fight = m_instance.getEncounter( "Teratotaur" );
    const bool active = fight && fight->getStatus() == Encounter::EncounterStatus::ACTIVE;
    for( auto it = m_doomed.begin(); it != m_doomed.end(); )
    {
      auto target = it->lock();
      if( target && target->hasStatusEffect( Doom ) )
      {
        const bool cleanse = !active || !target->isAlive() || target->getTerritoryId() != m_instance.getGuId() ||
                             onPanel( target->getPos(), tile->getPos() );
        if( !cleanse && now < m_doomDeadline )
        {
          ++it;
          continue;
        }
        target->removeSingleStatusEffectById( Doom );
        if( !cleanse )
          target->die();
      }
      it = m_doomed.erase( it );
    }
    if( m_doomed.empty() )
    {
      tile->setHidden( true );
      m_tile = ( m_tile + 1 ) % Tiles.size();
      m_doomDeadline = 0;
      m_partyDestination.reset();
    }
  }

  void Dungeon::updateCamio( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Camio" );
    if( fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
    {
      m_camioRaise = 0;
      return;
    }
    constexpr uint32_t demons[]{ 4265634, 4265636, 4265638, 4265639, 4265640 };
    std::vector< uint32_t > dead;
    Entity::CharaPtr target;
    for( auto layout : demons )
    {
      auto demon = fight->getBNpc( layout );
      if( !demon || !demon->isAlive() )
        dead.push_back( layout );
      else if( !target )
        target = demon->hateListGetHighest();
    }
    if( dead.empty() || dead.size() == std::size( demons ) )
      m_camioRaise = 0;
    else if( !m_camioRaise )
    {
      m_camioRaise = now + 25000;
      for( const auto& [ id, player ] : m_instance.getPlayers() )
        Network::Util::Packet::sendChat( *player, Common::ChatType::SystemMessage,
                                       "Defeat the remaining camios within 25 seconds to prevent their revival!" );
    }
    else if( target && now >= m_camioRaise )
    {
      for( auto layout : dead )
        if( auto raised = fight->spawnParticipant( layout, 0, 0, 0, nullptr, 0.f, target ) )
          raised->setHp( raised->getMaxHp() / 2 );
      m_camioRaise = 0;
    }
  }

  void Dungeon::updateGiants()
  {
    auto fight = m_instance.getEncounter( "Giants" );
    if( fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
      return;
    std::vector< Entity::BNpcPtr > relics;
    for( auto layout : { 4269779, 4269780, 4269781 } )
      if( auto relic = fight->getBNpc( layout ); relic && relic->isAlive() )
        relics.push_back( relic );
    if( relics.empty() )
    {
      fight->reset();
      return;
    }
    // Two points put the nearest relic above a sight pull. A single
    // ordinary attack can peel the giant away from the artifact.
    for( const auto& [ id, npc ] : m_instance.getBNpcs() )
    {
      if( !npc->isAlive() || !npc->getEnemyType() || npc->hateListGetHighestValue() > 1 ||
          fight->getBNpc( npc->getLayoutId() ) != npc )
        continue;
      auto relic = *std::min_element( relics.begin(), relics.end(), [&]( const auto& a, const auto& b ) {
        return Common::Util::distance( npc->getPos(), a->getPos() ) < Common::Util::distance( npc->getPos(), b->getPos() );
      } );
      npc->hateListAdd( relic, 2 );
      npc->aggro( relic );
    }
  }

  void Dungeon::updateQarn( const std::string& key, uint64_t now )
  {
    auto fight = m_instance.getEncounter( key );
    for( const auto& plate : Plates )
    {
      if( key != plate.fight )
        continue;
      auto head = fight->getBNpc( plate.head );
      auto panel = m_instance.getEObjByName( plate.panel );
      if( !head )
        return;
      // Check overlap with the head's hitbox, not only its centre.
      const bool aligned = onPanel( head->getPos(), panel->getPos(), 3.f + head->getRadius() );
      if( !head->isAlive() )
      {
        if( !aligned )
        {
          fight->reset();
          panel->setHidden( false );
          return;
        }
        panel->setHidden( true );
        if( plate.sideDoor )
          openGate( plate.sideDoor );
      }
      else
      {
        if( aligned != !!panel->getPermissionInvisibility() )
          panel->setHidden( aligned );
        if( auto target = head->hateListGetHighest(); target &&
            Common::Util::distance( target->getPos(), panel->getPos() ) < 25.f )
          m_partyDestination = panel->getPos();
        else if( m_partyDestination && onPanel( *m_partyDestination, panel->getPos() ) )
          m_partyDestination.reset();
      }
      return;
    }

    if( key == "Adjudicator" )
    {
      auto juror = fight->getBNpc( 4003480 );
      if( juror && !juror->isAlive() )
      {
        bool sealed = false;
        for( auto name : JurorPanels )
          sealed |= onPanel( juror->getPos(), m_instance.getEObjByName( name )->getPos(), 3.f + juror->getRadius() );
        if( !sealed )
          juror = fight->spawnParticipant( 4003480 );
      }
      for( auto name : JurorPanels )
      {
        auto panel = m_instance.getEObjByName( name );
        const bool active = juror && juror->isAlive();
        if( active == !!panel->getPermissionInvisibility() )
          panel->setHidden( !active );
      }
      if( juror && juror->isAlive() )
        m_partyDestination = m_instance.getEObjByName( "JurorSouth" )->getPos();
      else
        m_partyDestination.reset();

      constexpr uint32_t layouts[]{ 4323645, 4323648, 4323653, 4323654 };
      for( size_t i = 0; i < Verges.size(); ++i )
      {
        auto npc = fight->getBNpc( layouts[ i ] );
        auto field = m_instance.getEObjByName( Verges[ i ] );
        const bool active = npc && npc->isAlive();
        if( active == !!field->getPermissionInvisibility() )
        {
          field->setHidden( !active );
          if( active )
            field->setState( 5 );
        }
      }
    }
  }

  bool Dungeon::interactObjective( Entity::Player& player, Entity::EventObject& object )
  {
    const auto& name = object.getName();
    const auto content = m_instance.getInstanceContentId();
    if( content == 8 )
    {
      if( !isCurrentObjective( name ) )
        return true;
      if( name == "RunstopHeadgate" && !( m_instance.getDirectorVar( 0 ) & Ally ) )
      {
        Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "You need the Runstop Headgate key from the Goblin Pathfinder." );
        return true;
      }
      object.setState( eDoorState::Open );
      return false;
    }
    if( content == 10010 && std::find( BlueFlames.begin(), BlueFlames.end(), name ) != BlueFlames.end() )
    {
      object.setHidden( true );
      updateBlueFlames();
      return true;
    }
    if( content == 6 )
    {
      if( name.find( "Voidlamp" ) == 0 )
      {
        extinguishLamp( player, object );
        return true;
      }
      const auto keys = m_instance.getDirectorVar( TinyKeys );
      if( name.find( "Tinykey" ) == 0 )
      {
        if( !m_completed.insert( name ).second )
          return true;
        object.setHidden( true );
        m_instance.setVar( TinyKeys, keys + 1 );
        Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "You obtain a tiny key." );
        return true;
      }
      if( name.find( "Lockeddoor" ) == 0 )
      {
        if( !keys )
          Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "You need a tiny key to unlock this door." );
        else if( !m_completed.count( name ) )
        {
          m_instance.setVar( TinyKeys, keys - 1 );
          openGate( name );
        }
        return true;
      }
      if( isCurrentObjective( name ) )
      {
        const auto flags = m_instance.getDirectorVar( ManorObjectives );
        if( name == "Greenkey" )
          m_instance.setVar( ManorObjectives, flags | GreenKey );
        else if( name == "Yellowkey" )
          m_instance.setVar( ManorObjectives, flags | YellowKey );
        else if( name == "Bloodyparchment" )
          m_instance.setVar( ManorObjectives, flags | BloodyParchment );
        else if( name == "Sealedbarrier" )
          object.setAnimation( 3 );
      }
      else
      {
        const char* hint = name == "IvyDoor" ? "You need the green key." :
                           name == "CarnationDoor" ? "You need the yellow key." :
                           name == "Sealedbarrier" ? "You need the bloody parchment." : nullptr;
        if( hint )
          Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, hint );
      }
    }
    if( content == 9 )
    {
      for( const auto& relic : Relics )
      {
        if( name == relic.name )
        {
          if( ( name == "TheFlameofMagic" && !m_completed.count( "Sealeddoor_2" ) ) ||
              ( name == "TheFruitofKnowledge" && !m_completed.count( "Sealeddoor_1" ) ) )
            return true;
          m_completed.insert( name );
          object.setHidden( true );
          return true;
        }
        if( name == relic.pedestal )
        {
          if( m_completed.count( relic.name ) )
          {
            object.setHidden( true );
            openGate( relic.door );
          }
          return true;
        }
      }
      if( name == "Leftpan" || name == "Rightpan" )
      {
        if( m_completed.count( name == "Leftpan" ? "TheFlameofMagic" : "TheFruitofKnowledge" ) )
        {
          m_completed.insert( name );
          object.setHidden( true );
          m_instance.getEObjByName( name + "_1" )->setHidden( false );
        }
        return true;
      }
      if( name == "TheScalesofJudgment" && m_completed.count( "Leftpan" ) && m_completed.count( "Rightpan" ) &&
          !m_steps[ m_step ].objects.empty() )
        openGate( "RewardDoor" );
      return false;
    }
    if( content == 10004 && name == "Herbpatch" )
    {
      auto fight = m_instance.getEncounter( "GilTurtle" );
      auto turtle = fight->getBNpc( 3538835 );
      auto sprite = fight->getBNpc( 4098240 );
      if( turtle && turtle->isAlive() && turtle->getHpPercent() <= 25 && sprite && !sprite->isAlive() &&
          onPanel( turtle->getPos(), object.getPos(), 12.f ) )
      {
        for( uint32_t layout = 3538837; layout <= 3538842; ++layout )
          if( auto raider = fight->getBNpc( layout ); raider && raider->isAlive() )
            return true;
        object.setHidden( true );
        fight->setStatus( Encounter::EncounterStatus::SUCCESS );
        fight->removeBNpcs( true );
      }
      return true;
    }
    return false;
  }

  Entity::EventObjectPtr Dungeon::nearestLamp( const Common::Vector3& from ) const
  {
    Entity::EventObjectPtr result;
    if( !m_lampPhase )
      return result;
    for( auto name : Lamps )
    {
      auto lamp = m_instance.getEObjByName( name );
      if( !lamp->getPermissionInvisibility() &&
          ( !result || Common::Util::distance( from, lamp->getPos() ) < Common::Util::distance( from, result->getPos() ) ) )
        result = lamp;
    }
    return result;
  }

  bool Dungeon::extinguishLamp( Entity::Player& player, Entity::EventObject& lamp )
  {
    if( !m_lampPhase || lamp.getPermissionInvisibility() || !player.isAlive() ||
        player.getTerritoryId() != m_instance.getGuId() || Common::Util::distance( player.getPos(), lamp.getPos() ) > 7.f ||
        std::find( Lamps.begin(), Lamps.end(), lamp.getName() ) == Lamps.end() )
      return false;
    setLamp( lamp, false );
    return true;
  }

  void Dungeon::updateAmandine( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Amandine" );
    if( fight->getStatus() == Encounter::EncounterStatus::SUCCESS )
      m_instance.setVar( ManorObjectives, m_instance.getDirectorVar( ManorObjectives ) | Amandine );
    auto boss = fight->getBNpc( 3632938 );
    if( !boss || !boss->isAlive() || fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
    {
      if( m_lampPhase )
        for( auto name : Lamps )
          setLamp( *m_instance.getEObjByName( name ), false );
      m_lampPhase = 0;
      return;
    }
    const auto phase = boss->getHpPercent() <= 50 ? 2 : boss->getHpPercent() <= 75 ? 1 : 0;
    if( phase > m_lampPhase )
    {
      m_lampPhase = phase;
      for( auto name : Lamps )
        setLamp( *m_instance.getEObjByName( name ), true );
      m_lampPulse = now + 10000;
    }
    if( !m_lampPhase || now < m_lampPulse )
      return;
    m_lampPulse = now + 10000;
    const auto lit = std::count_if( Lamps.begin(), Lamps.end(), [&]( auto name ) {
      return !m_instance.getEObjByName( name )->getPermissionInvisibility();
    } );
    if( lit )
      for( const auto& target : dungeonParty( m_instance ) )
        if( auto member = target->getAsPlayer(); member && member->isAlive() && onPanel( member->getPos(), { -2, 17, 4 }, 35.f ) )
          member->takeDamage( static_cast< uint32_t >( lit * 30 ) );
  }

  void Dungeon::updatePathfinders()
  {
    // The village ambushes use dormant layouts. The first pair of Comet
    // Chasers already patrols the path and must never be spawned twice.
    struct Ambush
    {
      uint32_t coffer;
      uint32_t goblin;
      std::array< uint32_t, 3 > attackers;
    };
    static constexpr Ambush camps[] = {
      { 4002563, 4155136, { 3992769, 3977691, 3977692 } },
      { 4002566, 4000410, { 3977704, 3977705 } },
      { 4002572, 4000412, { 3977696, 3977697, 3977698 } },
      { 4002576, 4000414, { 3977699, 3977700, 3977701 } }
    };
    for( const auto& camp : camps )
    {
      auto coffer = std::find_if( m_treasure.begin(), m_treasure.end(),
        [&]( const auto& chest ) { return chest.layoutId == camp.coffer; } );
      if( coffer == m_treasure.end() || coffer->id )
        continue;

      auto it = m_rescues.find( camp.coffer );
      if( it == m_rescues.end() )
      {
        const auto& players = m_instance.getPlayers();
        if( std::none_of( players.begin(), players.end(), [&]( const auto& entry ) {
              return entry.second->isAlive() && Common::Util::distance( entry.second->getPos(), coffer->position ) < 19.f;
            } ) )
          continue;

        it = m_rescues.try_emplace( camp.coffer ).first;
        auto& rescue = it->second;
        auto goblin = m_instance.createBNpcFromLayoutIdNoPush( camp.goblin, 1750, Common::BNpcType::Friendly );
        if( !goblin )
          continue;
        goblin->setFlag( Entity::NoRoam | Entity::AutoAttackDisabled );
        m_instance.pushActor( goblin );
        rescue.pathfinder = goblin;
        goblinYell( m_instance, *goblin, 143 );
        for( auto layout : camp.attackers )
        {
          if( !layout )
            continue;
          auto mob = m_instance.getActiveBNpcByLayoutId( layout );
          if( !mob && layout != 3977691 && layout != 3977692 )
            mob = m_instance.createBNpcFromLayoutId( layout, 1250, Common::BNpcType::Enemy );
          if( !mob || !mob->isAlive() )
            continue;
          rescue.attackers.push_back( mob );
          if( !mob->hateListGetHighest() )
            mob->aggro( goblin );
        }
      }

      auto& rescue = it->second;
      auto goblin = rescue.pathfinder;
      if( !goblin )
        continue;
      if( !goblin->isAlive() )
      {
        // A failed rescue costs only its coffer and cannot be farmed by re-entry.
        rescue = {};
        continue;
      }
      if( !rescue.warned && goblin->getHpPercent() <= 25 )
      {
        goblinYell( m_instance, *goblin, 144 );
        rescue.warned = true;
      }
      if( std::any_of( rescue.attackers.begin(), rescue.attackers.end(),
                       []( const auto& mob ) { return mob->isAlive(); } ) )
        continue;
      goblinYell( m_instance, *goblin, 147 );
      m_completed.insert( coffer->objective );
      rescue = {};
    }
  }

  void Dungeon::updateBrayflox( const std::string& key, uint64_t now )
  {
    auto fight = m_instance.getEncounter( key );
    const bool active = fight->getStatus() == Encounter::EncounterStatus::ACTIVE;
    const bool cleared = fight->getStatus() == Encounter::EncounterStatus::SUCCESS;
    const auto mark = [&]( uint8_t bits ) {
      const auto flags = m_instance.getDirectorVar( 0 );
      if( ( flags & bits ) != bits )
        m_instance.setVar( 0, flags | bits );
    };

    if( key == "Pelican" )
    {
      if( cleared )
        mark( Runstop );
      if( !active )
      {
        m_nextWhistle = 0;
        return;
      }

      auto boss = fight->getBNpc( 3992765 );
      if( !m_nextWhistle )
        m_nextWhistle = now + 30000;
      if( !boss || !boss->isAlive() || now < m_nextWhistle || boss->getCurrentAction() )
        return;
      auto target = boss->hateListGetHighest();
      if( !target )
        return;
      playLongstopAction( m_instance, boss, 983, boss );
      m_nextWhistle = now + 35000;
      for( auto layout : { 4102260u, 4102269u, 4102276u } )
      {
        auto bird = fight->getBNpc( layout );
        if( !bird || !bird->isAlive() )
          fight->spawnParticipant( layout, 0, 0, 0, nullptr, 0.f, target );
      }
    }
    else if( key == "InfernoDrake" )
    {
      if( cleared )
        mark( Mudstop );
      if( !active )
      {
        m_nextBangToss = m_bangTossEnd = 0;
        return;
      }

      auto boss = fight->getBNpc( 4102301 );
      if( !boss || !boss->isAlive() || !fight->getBNpc( 4102303 ) )
        return;
      auto helper = fight->getBNpc( 4102292 );
      if( !helper )
      {
        helper = fight->spawnParticipant( 4102292 );
        if( !helper )
          return;
        goblinYell( m_instance, *helper, 151 );
        m_nextBangToss = now + 3000;
      }
      if( m_bangTossEnd && now >= m_bangTossEnd )
      {
        boss->hateListRemove( helper );
        m_bangTossEnd = 0;
      }
      if( now < m_nextBangToss || boss->getCurrentAction() )
        return;
      const auto tank = boss->hateListGetHighest();
      if( !tank )
        return;
      helper->face( boss->getPos() );
      helper->sendPositionUpdate( now );
      playLongstopAction( m_instance, helper, 990, boss );
      if( !boss->hasStatusEffect( 197 ) )
        boss->addStatusEffect( StatusEffect::make_StatusEffect( 197, boss, boss, 15000, 3000 ) );
      goblinYell( m_instance, *helper, 156 );
      boss->hateListAdd( helper, boss->hateListGetHighestValue() + 1 );
      m_bangTossEnd = now + 5000;
      m_nextBangToss = now + 21000;
      for( const auto& member : dungeonParty( m_instance ) )
      {
        auto player = member->getAsPlayer();
        if( !player || !player->isAlive() || player == tank ||
            Common::Util::distance( boss->getPos(), player->getPos() ) > 20.f )
          continue;
        if( auto controller = helper->getController() )
          controller->pathTo( player->getPos(), 1.f, AI::Controller::Controller::PathFlags::PreserveCombat );
        break;
      }
    }
    else if( key == "Hellbender" )
    {
      // The first dragon is part of this encounter. Touchdown finishes the
      // eft, then the party drives off Aiatar before the exit can unlock.
      auto dragon = fight->getBNpc( 3977798 );
      auto eft = fight->getBNpc( 3997806 );
      if( active && dragon && eft && eft->isAlive() )
        eft->takeDamage( eft->getHp(), false );
      if( cleared && dragon && dragon->isAlive() )
      {
        playLongstopAction( m_instance, dragon, 565, dragon );
        fight->removeBNpcs( true );
      }
    }
    else if( key == "Aiatar" )
    {
      // Event range 4105944 spans the entrance to Dragonsleep. Also handle
      // a player who crosses the thin trigger between two territory ticks.
      if( !( m_instance.getDirectorVar( 0 ) & Heart ) )
      {
        if( active || cleared )
          mark( Heart );
        else
          for( const auto& [ id, player ] : m_instance.getPlayers() )
            if( Common::Util::distance( player->getPos(), fight->getArenaCenter() ) <= 31.f )
            {
              mark( Heart );
              break;
            }
      }
      if( cleared )
        mark( Aiatar );
      updateAiatar( now );
    }
  }

  void Dungeon::updateAiatar( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Aiatar" );
    auto boss = fight->getBNpc( 3977791 );
    const bool active = boss && boss->isAlive() && fight->getStatus() == Encounter::EncounterStatus::ACTIVE;
    while( !m_toxicPools.empty() && ( !active || now >= m_toxicPools.front().expires ) )
    {
      m_instance.removeActor( m_toxicPools.front().actor );
      m_toxicPools.pop_front();
    }
    if( !active )
    {
      m_vomit.reset();
      m_toxicPulse = 0;
      return;
    }
    auto cast = boss->getCurrentAction();
    if( m_vomit && cast != m_vomit && !m_vomit->isInterrupted() && !m_vomit->getCastTimeRest() )
    {
      auto victim = boss->lookupTargetById( m_vomit->getTargetId() );
      if( victim && victim->isPlayer() && victim->getTerritoryId() == m_instance.getGuId() )
      {
        auto pool = std::make_shared< Entity::AreaObject >( m_instance.getNextActorId(), 563, 45, 196,
                                                           6.f, boss, victim->getPos() );
        m_instance.pushActor( pool );
        m_toxicPools.push_back( { pool, now + 45000 } );
      }
    }
    m_vomit = cast && cast->getId() == 563 ? cast : nullptr;
    if( m_toxicPools.empty() || now < m_toxicPulse )
      return;
    m_toxicPulse = now + 3000;
    auto inside = [&]( const auto& actor ) {
      return std::any_of( m_toxicPools.begin(), m_toxicPools.end(), [&]( const auto& pool ) {
        return onPanel( actor->getPos(), pool.actor->getPos(), 6.f );
      } );
    };
    if( inside( boss ) )
      boss->heal( boss->getMaxHp() / 50 );
    for( const auto& target : dungeonParty( m_instance ) )
    {
      auto player = target->getAsPlayer();
      if( !player || !player->isAlive() || !inside( player ) || player->hasStatusEffect( 18 ) )
        continue;
      auto poison = StatusEffect::make_StatusEffect( 18, boss, player, 6500, 3000 );
      poison->registerTickEffect( Common::ParamModifier::TickDamage, 45 );
      player->addStatusEffect( poison );
    }
  }

  void Dungeon::updateGraffias( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Graffias" );
    auto boss = fight->getBNpc( 3446839 );
    const bool active = boss && boss->isAlive() && fight->getStatus() == Encounter::EncounterStatus::ACTIVE;
    auto tail = fight->getBNpc( 3877515 );
    const bool exposed = active && tail && tail->isAlive();
    if( m_poisonPool && ( !exposed || now >= m_nextPool || boss->getId() != m_graffiasId ) )
    {
      m_instance.removeActor( m_poisonPool );
      m_poisonPool.reset();
    }
    if( !active || boss->getId() != m_graffiasId )
    {
      for( auto& pod : m_bossPods )
        if( m_instance.getActiveBNpcByEntityId( pod->getId() ) == pod )
          m_instance.removeActor( pod );
      m_bossPods.clear();
      m_stickyWeb.reset();
      m_deadlyThrust.reset();
      m_graffiasId = active ? boss->getId() : 0;
      if( !active )
        return;

      // The room's perimeter pods are dormant until the pull, and return on a wipe.
      for( auto layout : { 3853665, 3853667, 3853673, 3853675, 3853678, 3853684, 3853686,
                           3853694, 3853697, 3853698, 3853699, 3853700, 3925378 } )
      {
        if( auto pod = m_instance.createBNpcFromLayoutIdNoPush( layout, 90, Common::Enemy ) )
        {
          pod->resetFlags( Entity::PassiveObject );
          m_instance.pushActor( pod );
          m_bossPods.push_back( pod );
        }
      }
    }

    // Only completed casts produce a hazard. Retain the original Web target
    // even if the tank has regained enmity by the time the cast resolves.
    auto resolved = []( Action::ActionPtr& pending, const Entity::BNpcPtr& source, uint32_t id ) {
      auto current = source->getCurrentAction();
      auto last = pending;
      pending = current && current->getId() == id ? current : nullptr;
      return last && last != current && !last->isInterrupted() && !last->getCastTimeRest() ? last : nullptr;
    };
    if( auto web = resolved( m_stickyWeb, boss, 698 ) )
    {
      auto target = boss->lookupTargetById( web->getTargetId() );
      auto pod = m_instance.createBNpcFromLayoutIdNoPush( 3656521, 90, Common::Enemy );
      if( pod && target && target->isPlayer() )
      {
        pod->resetFlags( Entity::PassiveObject );
        pod->setPos( target->getPos(), false );
        m_instance.pushActor( pod );
        m_bossPods.push_back( pod );
      }
    }

    if( !exposed )
      m_deadlyThrust.reset();
    else
    {
      if( Common::Util::distance( tail->getPos(), boss->getPos() ) > 1.f )
        tail->setPos( boss->getPos() );
      if( resolved( m_deadlyThrust, tail, 702 ) && !m_poisonPool )
      {
        m_poisonPool = std::make_shared< Entity::AreaObject >( m_instance.getNextActorId(), 703, 45, 196,
                                                               6.f, tail, boss->getPos() );
        m_instance.pushActor( m_poisonPool );
        m_nextPool = now + 15000;
      }
    }
    if( m_poisonPool )
    {
      for( const auto& target : dungeonParty( m_instance ) )
      {
        auto player = target->getAsPlayer();
        if( !player || !player->isAlive() || player->getTerritoryId() != m_instance.getGuId() ||
            player->hasStatusEffect( 18 ) || !onPanel( player->getPos(), m_poisonPool->getPos(), 6.f ) )
          continue;
        auto poison = StatusEffect::make_StatusEffect( 18, boss, player, 6500, 3000 );
        poison->registerTickEffect( Common::ParamModifier::TickDamage, m_poisonPool->getActionPotency() );
        player->addStatusEffect( poison );
      }
    }
  }

  void Dungeon::updateBattrap( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "ToxicBattrap" );
    auto boss = fight->getBNpc( 3746647 );
    const bool active = boss && boss->isAlive() && boss->hateListGetHighest() &&
                        fight->getStatus() != Encounter::EncounterStatus::FAIL;
    if( m_poisonPool && ( !active || now >= m_nextPool || boss->getId() != m_poisonPool->getOwnerId() ) )
    {
      m_instance.removeActor( m_poisonPool );
      m_poisonPool.reset();
    }
    if( !active )
      return;

    // Leave the pool where the plant stood so the party can pull it away.
    constexpr float radius = 5.f;
    if( !m_poisonPool )
    {
      m_poisonPool = std::make_shared< Entity::AreaObject >( m_instance.getNextActorId(), 563, 35, 196,
                                                             radius, boss, boss->getPos() );
      m_instance.pushActor( m_poisonPool );
      m_nextPool = now + 15000;
    }
    std::set< Entity::GameObjectPtr > targets;
    for( const auto& [ id, player ] : m_instance.getPlayers() )
    {
      targets.insert( player );
      OfflineParty::addActionTargets( *player, targets, false, false );
    }
    for( const auto& actor : targets )
    {
      auto player = actor->getAsPlayer();
      if( !player || !player->isAlive() || player->getTerritoryId() != m_instance.getGuId() ||
          player->hasStatusEffect( 18 ) || !onPanel( player->getPos(), m_poisonPool->getPos(), radius ) )
        continue;
      auto poison = StatusEffect::make_StatusEffect( 18, boss, player, 6500, 3000 );
      poison->registerTickEffect( Common::ParamModifier::TickDamage, m_poisonPool->getActionPotency() );
      player->addStatusEffect( poison );
    }
  }

  void Dungeon::updateRedbellies( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Swarmpoint" );
    auto boss = fight->getBNpc( 2083864 );
    if( !boss || !boss->isAlive() || fight->getStatus() == Encounter::EncounterStatus::FAIL )
      return;
    auto target = boss->hateListGetHighest();
    const bool cast = now >= m_nextChanterCast;
    if( cast )
      m_nextChanterCast = now + 5000;
    for( const auto& [ id, npc ] : m_instance.getBNpcs() )
    {
      if( !npc->isAlive() || fight->getBNpc( npc->getLayoutId() ) != npc )
        continue;
      // The approach uses the layout link groups. Only the leader calls the
      // surviving outlaws, and an existing tank keeps its target.
      if( target && target->isAlive() && !npc->hateListGetHighest() )
        npc->aggro( target );
      // Chanter 148 carries a sword and shield. Only staff users cast Cure.
      if( !cast || npc->getBNpcNameId() != 84 || ( npc->getWeaponMain() & 0xffff ) != 801 ||
          !npc->hateListGetHighest() || npc->getCurrentAction() ||
          npc->hasStatusEffectByFlag( Common::StatusEffectFlag::LockActions ) )
        continue;
      Entity::BNpcPtr wounded;
      for( const auto& [ allyId, ally ] : m_instance.getBNpcs() )
      {
        if( !ally->isAlive() || !ally->hateListGetHighest() || ally->getHpPercent() >= 85 ||
            fight->getBNpc( ally->getLayoutId() ) != ally || Common::Util::distance( npc->getPos(), ally->getPos() ) > 30.f )
          continue;
        if( !wounded || ally->getHpPercent() < wounded->getHpPercent() )
          wounded = ally;
      }
      if( wounded )
        Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *npc, 1009, wounded->getId(), 0 );
    }
  }

  void Dungeon::updateGoblinBombs( const std::string& key, uint64_t now )
  {
    auto fight = m_instance.getEncounter( key );
    // The attackable layout and the solid crate share a bound instance.
    // Open the path as soon as the crate falls, before the guards die.
    for( const auto& name : m_steps[ m_step ].open )
    {
      auto gate = m_instance.getEObjByName( name );
      const auto& actors = m_instance.getBNpcs();
      const bool closed = std::any_of( actors.begin(), actors.end(), [ & ]( const auto& entry ) {
        const auto& npc = entry.second;
        return npc->getBoundInstanceId() == gate->getBoundInstanceId() && npc->isAlive() &&
               fight->getBNpc( npc->getLayoutId() ) == npc;
      } );
      const uint8_t state = closed ? 13 : 8;
      if( gate->getState() != state )
      {
      gate->setState( state );
      gate->setBarrier( closed );
      }
    }
    if( fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
    {
      m_nextBombVolley = 0;
      m_largeBombThrown = false;
      return;
    }
    if( !m_nextBombVolley )
      m_nextBombVolley = now + 1500;
    if( now < m_nextBombVolley )
      return;

    // Each fixed bomb layout casts its own ground circle.
    auto boss = fight->getBNpc( 3649693 );
    const bool large = boss && boss->getHpPercent() <= 15 && !m_largeBombThrown;
    size_t count = 2;
    if( boss )
      count = large ? 1 : 3 + 3 * std::min( 3, ( 100 - static_cast< int >( boss->getHpPercent() ) ) / 25 );
    m_nextBombVolley = now + ( boss ? 6500 : 5000 );
    Entity::CharaPtr target;
    std::vector< Entity::BNpcPtr > bombs;
    for( const auto& [ id, npc ] : m_instance.getBNpcs() )
    {
      if( !npc->isAlive() || fight->getBNpc( npc->getLayoutId() ) != npc )
        continue;
      if( npc->getBNpcNameId() == 1385 )
        bombs.push_back( npc );
      else if( !target )
        target = npc->hateListGetHighest();
    }
    if( !target || bombs.empty() )
      return;
    std::sort( bombs.begin(), bombs.end(), [ & ]( const auto& a, const auto& b ) {
      return Common::Util::distance( a->getPos(), target->getPos() ) < Common::Util::distance( b->getPos(), target->getPos() );
    } );
    std::vector< Common::Vector3 > selected;
    for( auto& bomb : bombs )
    {
      // Some layouts almost coincide. Do not stack unavoidable hits there.
      if( std::any_of( selected.begin(), selected.end(), [ & ]( const auto& pos ) {
            return Common::Util::distance( pos, bomb->getPos() ) < 4.f;
          } ) )
        continue;
      if( Common::Service< Manager::ActionMgr >::ref().handleTargetedAction(
            *bomb, large ? 1921 : 405, bomb->getId(), 0 ) )
      {
        selected.push_back( bomb->getPos() );
        if( large )
          m_largeBombThrown = true;
        if( selected.size() == count )
          break;
      }
    }
  }

  std::string Dungeon::startBossTest( Entity::Player& player, const std::string& choice )
  {
    if( !Common::isOfflineSession() || m_instance.getInstanceContentId() != 3 )
      return "Boss testing is available in offline Copperbell Mines.";

    struct Start
    {
      const char* key;
      Common::Vector3 position;
      float rotation;
      uint8_t firesand;
    };
    static const Start starts[] = {
      { "Kottos", { 43.f, -9.7f, -123.f }, 0.f, 0 },
      { "Ire", { 35.f, -38.f, 83.f }, 0.f, 1 },
      { "Gyges", { -93.f, -57.8f, 58.f }, -3.14f, 0 }
    };
    const Start* start = nullptr;
    if( choice == "1" || choice == "kottos" )
      start = &starts[ 0 ];
    else if( choice == "2" || choice == "ire" )
      start = &starts[ 1 ];
    else if( choice.empty() || choice == "3" || choice == "gyges" )
      start = &starts[ 2 ];
    else
      return "Use !boss 1 for Kottos, !boss 2 for Ichorous Ire or !boss for Gyges.";

    if( m_step || !m_used.empty() || !m_instance.isPlayerBound( player.getId() ) ||
        player.getTerritoryId() != m_instance.getGuId() || m_instance.getInstancePlayerCount() != 1 )
      return "Use !boss at the start of a fresh Copperbell run.";
    if( m_instance.getState() != InstanceContentState::DutyInProgress || !player.isLoadingComplete() ||
        !player.isAlive() || player.isInCombat() || player.hasAction() || player.isOccupiedByEvent() ||
        player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
      return "Wait until the duty starts and you are out of combat before using !boss.";
    for( const auto& key : m_optional )
      if( m_instance.getEncounter( key )->getStatus() != Encounter::EncounterStatus::IDLE )
        return "Use !boss before pulling the first group.";

    const auto target = std::find_if( m_steps.begin(), m_steps.end(), [ & ]( const Step& step ) {
      return step.encounters.size() == 1 && step.encounters.front() == start->key;
    } );
    if( target == m_steps.end() )
      return "The selected encounter is missing from this duty.";

    // Skip route steps without firing kill callbacks or unlocking skipped coffers.
    for( const auto& key : m_optional )
    {
      auto fight = m_instance.getEncounter( key );
      fight->removePlayers();
      fight->removeBNpcs( true );
    }
    m_optional.clear();
    for( auto it = m_steps.begin(); it != target; ++it )
    {
      for( const auto& name : it->objects )
        if( auto object = m_instance.getEObjByName( name ) )
          object->setHidden( true );
      for( const auto& gate : it->open )
        openGate( gate );
      if( it->sequence )
        m_instance.setVar( 0, *it->sequence );
    }
    // The first pinch for the last blast is normally collected before Ire.
    m_instance.setVar( 2, start->firesand );
    m_step = target - m_steps.begin();
    m_checkpoint = start->position;
    m_instance.getEObjByName( "Shortcut" )->setHidden( false );
    beginStep();
    player.setRot( start->rotation );
    player.setPos( start->position, true, true );
    OfflineParty::resetDuty( player );
    return std::string( "Boss test started at " ) + start->key + ". Wipes return here. Normal rewards and duty credit apply.";
  }

  void Dungeon::updateGyges( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "Gyges" );
    auto boss = fight->getBNpc( 2790304 );
    if( !boss || !boss->isAlive() )
      return;
    auto east = m_instance.getEObjByName( "unknown_3" );
    auto west = m_instance.getEObjByName( "unknown_4" );
    if( !east || !west )
      return;
    if( m_breach.bossId != boss->getId() )
    {
      m_breach = {};
      m_breach.bossId = boss->getId();
      for( auto wall : { east, west } )
      {
        wall->setHidden( false );
        wall->setAnimation( 1 );
        if( !wall->isCollisionEnabled() )
          wall->setCollisionEnabled( true );
      }
    }
    if( fight->getStatus() != Encounter::EncounterStatus::ACTIVE ||
        ( !m_breach.hits && m_breach.nextStrike.empty() && boss->getHpPercent() > 80 ) )
      return;

    // Both rock4 assets have show, three successive impacts, two partial
    // damage states and a fully broken state in their shared-group slots.
    constexpr uint32_t servants[] = { 3632936, 3632937 };
    const auto release = []( const Entity::BNpcPtr& actor ) {
      actor->removeFlag( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled );
      actor->setFlag( Entity::NoRoam );
      actor->setCanSwapTarget( true );
    };
    auto strike = [ & ]( const Entity::BNpcPtr& actor, uint32_t layout, const Common::Vector3& approach,
                         const Entity::EventObjectPtr& wall, uint32_t action ) {
      if( !actor || !actor->isAlive() || actor->getCurrentAction() )
        return;
      auto rock = fight->getBNpc( layout );
      if( !rock )
        rock = fight->spawnParticipant( layout );
      if( !rock )
        return;
      using PathFlags = AI::Controller::Controller::PathFlags;
      auto approachWall = [ & ]( PathFlags mode ) {
        if( auto controller = actor->getController() )
          controller->pathTo( approach, 1.f, static_cast< PathFlags >( mode | PathFlags::PreserveCombat ) );
      };
      auto& due = m_breach.nextStrike[ actor->getId() ];
      if( !due )
      {
        for( const auto& [ id, player ] : m_instance.getPlayers() )
          Network::Util::Packet::sendChat( *player, Common::ChatType::SystemMessage,
            actor == boss ? "Gyges the Great is attempting to break through the wall!" :
                            "A stone servant is attempting to break through the wall!" );
        actor->setCanSwapTarget( false );
        actor->setTargetId( rock->getId() );
        actor->setFlag( Entity::AutoAttackDisabled );
        actor->removeFlag( Entity::NoRoam );
        approachWall( PathFlags::IgnoreActorCollision );
        // A servant has to cross the entire arena before it can hit the far wall.
        due = now + 18000;
        return;
      }
      if( !actor->hasFlag( Entity::Immobile ) )
      {
        auto controller = actor->getController();
        if( !controller )
          return;
        if( Common::Util::distance( actor->getPos(), wall->getPos() ) > 8.f )
        {
          if( !controller->getPath().m_active || now >= due )
          {
            approachWall( PathFlags::IgnoreNavmesh );
            due = now + 18000;
          }
          return;
        }
        controller->getPath().m_active = false;
        actor->face( rock->getPos() );
        actor->sendPositionUpdate( now );
        actor->setFlag( Entity::NoRoam | Entity::Immobile | Entity::TurningDisabled );
        due = now + 1000;
      }
      if( now < due )
        return;
      due = now + 3500;
      Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *actor, action, rock->getId(), 0 );
      const auto hit = m_breach.hits++ % 3 + 1;
      wall->setAnimation( 1u << hit );
      if( hit < 3 )
      {
        rock->setHp( rock->getMaxHp() * ( 3 - hit ) / 3 );
        return;
      }
      wall->setCollisionEnabled( false );
      fight->removeBNpc( layout );
      m_instance.removeActor( rock );
      release( actor );
    };

    if( m_breach.hits < 3 )
    {
      strike( boss, 3445126, { -78.f, -57.f, 3.f }, east, 693 );
      if( m_breach.hits < 3 )
        return;
    }
    // The two servant layouts are reusable slots. Before the second breach
    // both cross from the east. Afterwards both openings supply attackers.
    if( now >= m_breach.nextServant )
    {
      for( size_t i = 0; i < std::size( servants ); ++i )
      {
        const auto slot = ( m_breach.servants + i ) % std::size( servants );
        auto prior = fight->getBNpc( servants[ slot ] );
        if( prior && prior->isAlive() )
          continue;
        if( prior )
          m_breach.nextStrike.erase( prior->getId() );
        const Common::Vector3 westSpawn{ -119.f, -57.f, 33.f };
        auto add = fight->spawnParticipant( servants[ slot ], 0, 0, 0,
          m_breach.hits == 6 && slot == 1 ? &westSpawn : nullptr, 0.f, boss->hateListGetHighest() );
        if( add )
        {
          m_breach.servants = static_cast< unsigned >( slot + 1 );
          m_breach.nextServant = now + ( m_breach.hits == 6 ? 12000 : 24000 );
        }
        break;
      }
    }
    for( auto layout : servants )
    {
      auto add = fight->getBNpc( layout );
      if( m_breach.hits < 6 )
        strike( add, 3445130, { -119.f, -57.f, 33.f }, west, 695 );
      if( m_breach.hits == 6 )
        break;
    }
    if( m_breach.hits == 6 )
    {
      m_breach.nextServant = std::min( m_breach.nextServant, now + 12000 );
      for( auto layout : servants )
        if( auto add = fight->getBNpc( layout ); add && add->isAlive() && !add->getCanSwapTarget() )
          release( add );
    }
  }

  void Dungeon::updateBlueFlames()
  {
    auto fight = m_instance.getEncounter( "Buso" );
    auto boss = fight->getBNpc( 4102193 );
    if( !boss )
      return;
    if( m_busoId != boss->getId() )
    {
      // Rebuild the three original fires only when a new attempt starts.
      if( m_busoId )
        for( size_t i = 0; i < BlueFlames.size(); ++i )
          m_instance.getEObjByName( BlueFlames[ i ] )->setHidden( i >= 3 );
      m_busoId = boss->getId();
      m_fallenHounds.clear();
    }
    constexpr std::array< uint32_t, 3 > hounds{ 4102196, 71001001, 71001002 };
    for( size_t i = 0; i < hounds.size(); ++i )
    {
      auto hound = fight->getBNpc( hounds[ i ] );
      if( hound && !hound->isAlive() && m_fallenHounds.insert( hound->getId() ).second )
      {
        auto fire = m_instance.getEObjByName( BlueFlames[ 3 + i ] );
        fire->setPos( hound->getPos(), true, false );
        fire->setHidden( false );
      }
    }
    const bool lit = std::any_of( BlueFlames.begin(), BlueFlames.end(), [&]( auto name ) {
      return !m_instance.getEObjByName( name )->getPermissionInvisibility();
    } );
    if( boss->isAlive() && lit && !boss->hasStatusEffect( DamageUp ) )
    {
      const std::vector< Action::StatusModifier > modifiers{ { Common::ParamModifier::DamageDealtPercent, 30 } };
      boss->addStatusEffect( StatusEffect::make_StatusEffect( DamageUp, boss, boss, 0, modifiers, 0, 3000 ) );
    }
    else if( !lit && boss->hasStatusEffect( DamageUp ) )
      boss->removeSingleStatusEffectById( DamageUp );
  }

  void Dungeon::updateBubbles( uint64_t now )
  {
    auto fight = m_instance.getEncounter( "ToxicTamlyn" );
    auto boss = fight->getBNpc( 4098729 );
    if( !boss || !boss->isAlive() || fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
    {
      m_bubbleTimers.clear();
      return;
    }
    for( auto layout : { 4098752, 4098758, 71000902, 71000903, 71000904 } )
    {
      auto bubble = fight->getBNpc( layout );
      if( !bubble || !bubble->isAlive() )
        continue;
      const bool acid = layout == 4098758;
      auto timer = m_bubbleTimers.emplace( layout, now + ( acid ? 6000 : 12000 ) ).first;
      if( now < timer->second )
        continue;
      auto pos = bubble->getPos();
      fight->removeBNpc( layout );
      m_instance.removeActor( bubble );
      if( acid )
      {
        for( const auto& target : dungeonParty( m_instance ) )
        {
          auto member = target->getAsPlayer();
          if( !member || !member->isAlive() || !onPanel( member->getPos(), pos, 5.f ) )
            continue;
          member->takeDamage( 90 );
          if( member->isAlive() && !member->hasStatusEffect( 18 ) )
          {
            auto poison = StatusEffect::make_StatusEffect( 18, boss, member, 9000, 3000 );
            poison->registerTickEffect( Common::ParamModifier::TickDamage, 30 );
            member->addStatusEffect( poison );
          }
        }
      }
      else
      {
        for( auto jam : { 4098739, 71000901 } )
        {
          auto active = fight->getBNpc( jam );
          if( active && active->isAlive() )
            continue;
          fight->spawnParticipant( jam, 0, 0, 0, &pos, 0.f, boss->hateListGetHighest() );
          break;
        }
      }
    }
  }

  void Dungeon::updateTerminals( uint64_t now )
  {
    if( m_step >= m_steps.size() || m_instance.getState() != InstanceContentState::DutyInProgress )
      return;
    for( const auto& name : m_steps[ m_step ].objects )
    {
      if( name.find( "Magitekterminal" ) != 0 || !isCurrentObjective( name ) )
        continue;
      auto terminal = m_instance.getEObjByName( name );
      bool occupied = false;
      for( const auto& [ id, player ] : m_instance.getPlayers() )
      {
        if( !player || !player->isAlive() || !m_instance.isPlayerBound( id ) ||
            Common::Util::distance( player->getPos(), terminal->getPos() ) > 3.5f )
          continue;
        occupied = true;
        auto [ it, started ] = m_terminalSince.emplace( name, now );
        if( started )
          terminal->setState( 12 );
        if( now >= it->second + 4000 )
        {
          interact( *player, *terminal );
          return; // A completed set can change the active step.
        }
        break;
      }
      if( !occupied && m_terminalSince.erase( name ) )
        terminal->setState( 3 );
    }
  }

  void Dungeon::updateObjectives( const std::string& key, uint64_t now )
  {
    const auto content = m_instance.getInstanceContentId();
    if( content == 13 && key == "AllSeeingEye" )
    {
      auto fight = m_instance.getEncounter( key );
      auto eye = fight->getBNpc( 70001301 );
      if( eye && eye->isAlive() && fight->getStatus() == Encounter::EncounterStatus::ACTIVE )
      {
        // The tank brings the Eye into the light. Use the same positions
        // for its damage gate and the party's movement instruction.
        const char* lights[] = { "sgvf_r1r1_b0173_4", "sgvf_r1r1_b0173_3", "sgvf_r1r1_b0173_5" };
        const int phase = eye->getHpPercent() > 66 ? 0 : eye->getHpPercent() > 33 ? 1 : 2;
        for( int i = 0; i < 3; ++i )
        {
          auto light = m_instance.getEObjByName( lights[ i ] );
          if( ( light->getPermissionInvisibility() == 0 ) != ( i == phase ) )
            light->setHidden( i != phase );
          if( i == phase )
            m_partyDestination = light->getPos();
        }
        const bool lit = Common::Util::distance( eye->getPos(), *m_partyDestination ) < 10.f;
        eye->setInvincibilityType( lit ? Common::InvincibilityNone : Common::InvincibilityIgnoreDamage );
      }
      else
        m_partyDestination.reset();
    }
    if( content == 20003 && key == "Garuda" )
    {
      auto boss = m_instance.getEncounter( key )->getBNpc( 4246177 );
      const bool gone = boss && boss->getHpPercent() <= 50;
      for( int i = 0; i < 4; ++i )
      {
        auto rock = m_instance.getEObjByName( i ? "sgbg_r1fa_a_rockcol_" + std::to_string( i ) : "sgbg_r1fa_a_rockcol" );
        if( ( rock->getPermissionInvisibility() != 0 ) != gone )
          rock->setHidden( gone );
      }
    }
    if( content == 3 && key == "Gyges" )
      updateGyges( now );
    if( content == 6 && key == "Sentry" )
    {
      auto fight = m_instance.getEncounter( key );
      auto sentry = fight->getBNpc( 3633689 );
      if( sentry && sentry->isAlive() && sentry->getHpPercent() <= 50 && fight->getStatus() == Encounter::EncounterStatus::ACTIVE )
      {
        fight->setStatus( Encounter::EncounterStatus::SUCCESS );
        fight->removeBNpcs( true );
      }
    }
    if( content == 9 )
      updateQarn( key, now );
    if( content == 10013 )
      updateCamio( now );
    if( content == 10014 )
      updateGiants();
    if( content == 10005 )
      updateBattrap( now );
    if( content == 10006 )
      updateRedbellies( now );
    if( content == 10008 )
      updateGoblinBombs( key, now );
    if( content == 10009 )
      updateBubbles( now );
    if( content == 10010 )
      updateBlueFlames();
    if( content == 10004 && key == "GilTurtle" )
    {
      auto fight = m_instance.getEncounter( key );
      auto turtle = fight->getBNpc( 3538835 );
      auto sprite = fight->getBNpc( 4098240 );
      if( turtle && turtle->getHpPercent() <= 25 && sprite && !sprite->isAlive() )
        m_partyDestination = m_instance.getEObjByName( "Herbpatch" )->getPos();
      else
        m_partyDestination.reset();
    }
  }
}
