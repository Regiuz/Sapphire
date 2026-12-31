#include "Dungeon.h"
#include "InstanceContent.h"

#include <Action/Action.h>
#include <Action/ActionResultBuilder.h>
#include <Actor/BNpc.h>
#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Manager/ActionMgr.h>
#include <Manager/PlayerMgr.h>
#include <Manager/WarpMgr.h>
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <xiv_offline/OfflineParty.h>

#include <DatCategories/InstanceObject.h>

#include <algorithm>
#include <cmath>

namespace Sapphire::World
{
  namespace
  {
    constexpr uint32_t Reaper = 17; // MountAction 3. Mount 6 has the cosmetic weapons.
    constexpr uint32_t Cannon = 1128;
    constexpr uint32_t Photon = 1129;
    // Each terminal has a different lock. The north passage is optional.
    struct KeyLock
    {
      uint32_t soldier, base, layout;
      const char *pickup, *terminal, *gate, *encounter;
    };
    constexpr KeyLock Locks[] = {
      { 4301925, 2000837, 4303033, "Imperialidentificationkey", "Magitekterminal_4", "unknown_13", "Colossus" },
      { 4303063, 2000838, 4303112, "Imperialidentificationkey_1", "Magitekterminal_7", "unknown_23", "Colossus" },
      { 4303132, 2000840, 4304809, "Imperialidentificationkey_2", "Magitekterminal_8", "unknown_27", "Colossus" },
      { 4304969, 2000839, 4307952, "Imperialidentificationkey_3", "Magitekterminal_16", "unknown_34", "Nero" }
    };
    struct Shaft
    {
      const char* platform;
      const char* calls[ 2 ]; // low, high
      const char* switches[ 2 ];
      const char* gates[ 2 ];
      Common::Vector3 center;
      float rise, angle;
      uint64_t duration;
    };

    // SGSettings of q3_lift2 and q3_elvt4. The moving cars have different timelines.
    const Shaft Shafts[] = {
      { "unknown_28", { "Magitekterminal_12", "Magitekterminal_9" },
        { "Magitekterminal_11", "Magitekterminal_10" }, { "sgpl_w_transparent05_1", "sgpl_w_transparent05" },
        { 174.f, 46.788f, 0.f }, 29.212f, 0.f, 10000 },
      { "unknown_33", { "Magitekterminal_13", "Magitekterminal_17" },
        { "Magitekterminal_14", "Magitekterminal_15" }, { "sgpl_w_transparent05_2", "sgpl_w_transparent05_3" },
        { 149.2f, 46.692f, -32.8f }, 55.139f, 0.916298f, 14000 }
    };

    bool onDeck( const Shaft& shaft, const Common::Vector3& pos )
    {
      const auto delta = pos - shaft.center;
      const float c = std::cos( shaft.angle ), s = std::sin( shaft.angle );
      return std::abs( delta.x * c - delta.z * s ) <= 5.f &&
             std::abs( delta.x * s + delta.z * c ) <= 5.f;
    }
    // q1_bre01..04 plus q4_gate4 and q5_gate1 share slots 1 (intact), 2 (impact) and 4 (wreckage).
    constexpr const char* Breaches[] = { "unknown_14", "unknown_18", "unknown_16", "unknown_17",
                                         "unknown_35", "unknown_43", "unknown_39", "unknown_40",
                                         "unknown_41", "unknown_42" };
    // The last passage is shared by the two opposing arms.
    constexpr const char* ArmBarriers[] = { "sgpl_w_transparent05_6", "sgpl_w_transparent05_4", "sgpl_w_transparent05_5" };

    // The two q5_doa01 doors are separate from Nero's temporary arena seals.
    // The client layout starts both closed. Persist slot 4 (opened) for re-entry.
    void openResearchDoor( InstanceContent& instance, const char* name )
    {
      auto door = instance.getEObjByName( name );
      door->setState( eDoorState::Open );
      door->setAnimation( 4 );
      door->setCollisionEnabled( false );
    }

    // w1d5 PopRanges 4305648 and 4305699 face the bosses from the near edges.
    // At PopRange 4305123 the 3.3 client snaps through the sloping deck
    // to the enclosed floor beneath it. Land at the foot of the same ramp,
    // between the spare armor and the first patrol, facing down the walk.
    const Common::Vector3 OuterWalk{ 121.f, 66.5f, -69.f };
    constexpr float OuterWalkFacing = -0.75f;
    const Common::Vector3 GaiusArena{ -543.411f, -268.f, 220.136f };
    const Common::Vector3 UltimaArena{ -753.586f, -400.132f, -600.022f };
    const Common::Vector3 ResearchLift{ 145.f, 22.f, 7.f };
    const Common::Vector3 NeroEntrance{ -123.f, -104.f, 0.f };
    const Common::Vector3 GaiusLift{ -235.f, -104.f, -17.f };
    const Common::Vector3 Research{ 127.105f, -102.7004f, 0.175f };
    const Common::Vector3 Porta{ -768.728f, -343.998f, -0.660f }; // 4305684, before the entryway
  }

  void Dungeon::initPraetorium()
  {
    static_assert( std::size( Locks ) == std::tuple_size_v< decltype( m_prae.keys ) > );
    // Keep the controllers alive after victory so a returning client sees
    // the released wall. Persistent objects still need the arena on/off
    // timelines and full hide mask used by temporary seals.
    for( auto name : { "sgvf_w_lvd_b0118_1", "sgvf_w1d5_bossA_lvd_b0118",
                       "sgvf_w_lvd_b0118_2", "sgvf_w_lvd_b0118_4",
                       "sgvf_w_lvd_b0118_3", "sgvf_w_lvd_b0118" } )
      m_instance.getEObjByName( name )->prepareArenaSeal( false );
    // Separate passage seals stand between each arena and its next console.
    for( auto name : { "sgvf_w_lvd_b0118_3", "sgvf_w_lvd_b0118" } )
      m_instance.getEObjByName( name )->setBarrier( true );
    m_prae.lifts[ 0 ].upper = true;
    for( size_t i = 0; i < m_prae.lifts.size(); ++i )
    {
      // The safety grilles are separate from the arena seals. Mask 1 hides
      // the controller but can leave the client's shared collision active.
      for( const auto name : Shafts[ i ].gates )
        m_instance.getEObjByName( name )->setHideMask( 7 );
      setPraetoriumLift( i, false );
    }
    m_instance.getEObjByName( "unknown_46" )->setAnimation( 1 );
    // Retries use the same battlefield. Only reveal controls for unlocked floors.
    for( auto name : { "Shortcut_1", "Shortcut_2", "Shortcut_3", "Shortcut_4", "Shortcut_5",
                       "Shortcut_6", "Shortcut_7", "Magitekarmor", "Magitekarmor_1", "Magitekarmor_2",
                       "Magitekarmor_3", "Identificationkeyreader",
                       "Magitekterminal_18", "PortaDecumanaentryway" } )
      m_instance.getEObjByName( name )->setHidden( true );
    m_instance.getEObjByName( "Magitekterminal_5" )->setState( 10 );
    for( const auto& lock : Locks )
    {
      auto gate = m_instance.getEObjByName( lock.gate );
      gate->setHideMask( 7 );
      gate->setBarrier( true );
    }
    auto hallGate = m_instance.getEObjByName( "unknown_36" );
    hallGate->setHideMask( 7 );
    hallGate->setBarrier( true );
    // q1_gate2 is animated. A separate invisible wall spans its approach.
    m_instance.getEObjByName( "unknown_13" )->setAnimation( 1 ); // closed
    static_assert( std::size( Breaches ) == std::tuple_size_v< decltype( m_prae.breachDue ) > );
    for( auto name : Breaches )
      m_instance.getEObjByName( name )->setAnimation( 1 );
    for( auto name : { "sgpl_w_transparent04", "sgpl_w_transparent06" } )
    {
      auto gate = m_instance.getEObjByName( name );
      gate->setHideMask( 7 );
      gate->setBarrier( true );
    }
    for( auto name : { "unknown_35", "unknown_43" } )
    {
      auto gate = m_instance.getEObjByName( name );
      gate->setBarrier( true, gate->getId() );
    }
    for( auto name : ArmBarriers )
    {
      auto gate = m_instance.getEObjByName( name );
      gate->setHideMask( 7 );
      gate->setBarrier( true, gate->getId() );
    }
    // The ramp doors stay shut until the first Magitek armor boarding.
    for( auto name : { "unknown_29", "unknown_30" } )
    {
      auto gate = m_instance.getEObjByName( name );
      gate->setState( eDoorState::Closed );
      gate->setHideMask( 7 );
      gate->setBarrier( true );
    }
  }

  void Dungeon::checkpointPraetorium( Praetorium::Stop stop, const Common::Vector3& position )
  {
    // A return lift or late passenger must never roll back the party respawn.
    if( stop <= m_prae.furthest )
      return;
    m_prae.furthest = stop;
    m_checkpoint = position;
    m_instance.getEObjByName( "Shortcut" )->setHidden( false );
  }

  void Dungeon::advancePraetorium( const std::string& cleared )
  {
    using Stop = Praetorium::Stop;
    auto show = [ & ]( const char* name ) { m_instance.getEObjByName( name )->setHidden( false ); };
    if( cleared == "Colossus" || cleared == "Nero" )
    {
      for( size_t i = 0; i < m_prae.keys.size(); ++i )
        if( cleared == Locks[ i ].encounter )
        {
          if( auto pickup = m_instance.getEObjByName( Locks[ i ].pickup ) )
            pickup->setHidden( true );
          m_prae.keys[ i ].carrier.reset();
        }
    }
    if( cleared == "Cohort" )
      m_instance.getEObjByName( "Magitekterminal_5" )->setState( 11 );
    if( cleared == "Colossus" )
    {
      // Enable the lifts once. Later boss victories must not interrupt a ride
      // or close the landing on a party member catching up.
      for( size_t i = 0; i < m_prae.lifts.size(); ++i )
        setPraetoriumLift( i, true );
      show( "Identificationkeyreader" );
      for( auto name : { "Magitekarmor", "Magitekarmor_1", "Magitekarmor_2", "Magitekarmor_3" } )
        show( name );
      auto spawn = [ & ]( uint32_t layout, uint32_t hp ) {
        auto npc = m_instance.createBNpcFromLayoutIdNoPush( layout, hp, Common::Enemy );
        if( !npc )
          throw std::runtime_error( "Missing Praetorium layout " + std::to_string( layout ) );
        npc->setEncounterHp( hp );
        npc->resetFlags( Entity::Immobile | Entity::NoRoam | Entity::PassiveObject | Entity::AutoAttackDisabled );
        m_instance.pushActor( npc );
        return npc;
      };
      m_prae.bulkhead = spawn( 4305204, 33336 );
      m_prae.blastDoor = spawn( 4305338, 33336 );
      for( auto layout : { 4305246, 4305285, 4305328, 4305330 } )
        m_prae.arms.push_back( spawn( layout, 32723 ) );
    }
    if( cleared == "Nero" )
    {
      openResearchDoor( m_instance, "unknown_44" );
      m_instance.getEObjByName( "sgvf_w_lvd_b0118_3" )->setBarrier( false );
      show( "Magitekterminal_18" );
      show( "Shortcut_2" );
      checkpointPraetorium( Stop::Lift, GaiusLift );
      show( "Shortcut_6" );
      for( auto name : { "Magitekarmor", "Magitekarmor_1", "Magitekarmor_2", "Magitekarmor_3" } )
        m_instance.getEObjByName( name )->setHidden( true );
      // Retire the matching client obstacles too if any arm was bypassed.
      for( size_t i = 0; i < m_prae.arms.size(); ++i )
        if( auto& arm = m_prae.arms[ i ]; arm->isAlive() )
        {
          m_instance.removeActor( arm );
          startPraetoriumBreach( 6 + i );
        }
      for( auto name : ArmBarriers )
        m_instance.getEObjByName( name )->setBarrier( false );
      m_prae.arms.clear();
    }
    if( cleared == "Gaius" )
    {
      m_instance.getEObjByName( "sgvf_w_lvd_b0118" )->setBarrier( false );
      m_prae.echelonDue = m_prae.loopDue = 0;
      m_instance.getEObjByName( "unknown_10" )->setAnimation( 2 );
      m_instance.getEObjByName( "sgbg_w1d5_q6_lift2" )->setAnimation( 8 );
      show( "PortaDecumanaentryway" );
      show( "Shortcut_1" );
      checkpointPraetorium( Stop::Porta, Porta );
    }
    if( cleared == "Ultima" )
    {
      // PopRange 4305700. Defer occupied viewers as at the two preceding landings.
      m_prae.furthest = Stop::Reborn;
      for( const auto& [ id, member ] : m_instance.getPlayers() )
        if( member && member->isAlive() && m_instance.isPlayerBound( id ) )
          m_prae.riders[ id ].transfer = Stop::Reborn;
      for( auto name : { "Shortcut_3", "Shortcut_4", "Shortcut_5" } )
        show( name );
    }

    if( cleared == "Colossus" || cleared == "Nero" || cleared == "Gaius" )
      for( const auto& [ id, viewer ] : m_instance.getPlayers() )
        if( viewer && m_instance.isPlayerBound( id ) && viewer->isAlive() )
        {
          auto& state = m_prae.riders[ id ];
          state.movie = cleared == "Colossus" ? 281 : cleared == "Nero" ? 284 : 374;
          state.playing = false;
        }
  }

  void Dungeon::leavePraetorium( Entity::Player& player )
  {
    if( player.getCurrentMount() == Reaper )
      player.setMount( 0 );
    for( auto& car : m_prae.lifts )
      car.passengers.erase( player.getId() );
    OfflineParty::endLift( player );
    m_prae.riders[ player.getId() ].transfer = Praetorium::Stop::Start;
    // Keep reader authorization and the viewed flag across a duty reset.
    auto& state = m_prae.riders[ player.getId() ];
    state.movie = 0;
    state.playing = false;
  }

  void Dungeon::movePraetorium( Entity::Player& player, const Common::Vector3& position )
  {
    // A cross-room move must complete before the next director scene starts.
    using Stop = Praetorium::Stop;
    switch( m_prae.furthest )
    {
      case Stop::Gaius: return warpPraetorium( player, position, -1.510f );
      case Stop::Porta: return warpPraetorium( player, position, -1.488f );
      case Stop::Ultima: return warpPraetorium( player, position, -1.595f );
      case Stop::Reborn: return warpPraetorium( player, position, -1.632f );
      default: break;
    }
    player.setPos( position, true, true );
    OfflineParty::rideLift( player, position );
  }

  void Dungeon::startPraetoriumBreach( size_t index )
  {
    auto section = m_instance.getEObjByName( Breaches[ index ] );
    if( section->getAnimation() != 1 )
      return;
    section->setAnimation( 2 );
    // 30 fps. The arm housings break over 81 frames and the bulkhead over 121.
    m_prae.breachDue[ index ] = m_prae.clock + ( index >= 6 ? 2700 : index == 4 ? 4034 : 4000 );
  }

  void Dungeon::syncPraetoriumKeys()
  {
    uint8_t held = 0;
    for( const auto& key : m_prae.keys )
      if( key.state == Praetorium::Key::Held )
        ++held;
    m_instance.setVar( 1, held );
  }

  bool Dungeon::hasPraetoriumKeyFor( const std::string& terminal ) const
  {
    for( size_t i = 0; i < m_prae.keys.size(); ++i )
      if( terminal == Locks[ i ].terminal )
        return m_prae.keys[ i ].state == Praetorium::Key::Held;
    return false;
  }

  void Dungeon::interactPraetorium( Entity::Player& player, const std::string& name )
  {
    auto& rider = m_prae.riders[ player.getId() ];
    if( rider.movie || rider.transfer != Praetorium::Stop::Start || player.isInCutscene() ||
        player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
      return;
    if( name.rfind( "Shortcut", 0 ) == 0 && m_checkpoint && !player.isInCombat() )
    {
      if( player.getCurrentMount() == Reaper && m_prae.blastDoorOpen )
        player.setMount( 0 );
      movePraetorium( player, *m_checkpoint );
      return;
    }
    const auto& current = m_steps[ m_step ].encounters.front();
    using Stop = Praetorium::Stop;
    using Key = Praetorium::Key;
    auto announce = [&]( uint32_t id ) { m_instance.sendEventLogMessage( player, m_instance, id ); };
    for( size_t i = 0; i < m_prae.keys.size(); ++i )
    {
      const auto& lock = Locks[ i ];
      auto& key = m_prae.keys[ i ];
      // A party may return to the optional north gate with its unused key.
      if( current != lock.encounter && key.state != Key::Held )
        continue;
      if( name == lock.pickup )
      {
        if( key.state == Key::Dropped )
        {
          key.state = Key::Held;
          syncPraetoriumKeys();
          m_instance.getEObjByName( name )->setHidden( true );
          announce( 2152 );
        }
        return;
      }
      if( name != lock.terminal )
        continue;
      if( key.state == Key::Held )
      {
        key.state = Key::Used;
        syncPraetoriumKeys();
        auto gate = m_instance.getEObjByName( lock.gate );
        if( gate->getBoundInstanceId() == 4118536 )
        {
          // Keep the moving gate visible. Do not restart it on a second click.
          gate->setAnimation( 4 ); // open
          m_prae.deckGateDue = m_prae.clock + 2334; // 70 frames at 30 Hz
          startPraetoriumBreach( 1 );
        }
        else
        {
          if( gate->getBoundInstanceId() == 4186210 )
            gate->setState( eDoorState::Open );
          else if( gate->getBoundInstanceId() == 4309445 || gate->getBoundInstanceId() == 4119461 )
            gate->setAnimation( 2 ); // q4_gate2: opened
          gate->setBarrier( false );
        }
        if( i == 2 )
          checkpointPraetorium( Stop::Command, { 212.f, 76.f, 0.f } );
        announce( i == 2 ? 2158 : 2153 );
      }
      else if( key.state != Key::Used )
        announce( 2154 );
      return;
    }
    if( current == "Colossus" )
    {
      if( name == "Magitekterminal_5" )
      {
        const Common::Vector3 deck{ 196.064f, 156.f, 7.567f };
        warpPraetorium( player, deck, 0.504f );
        checkpointPraetorium( Stop::Deck, deck );
      }
      else if( name == "Magitekterminal_6" )
        warpPraetorium( player, { 195.217f, 186.f, -5.482f }, 2.599f );
      else if( name == "Magitektransporter" && !m_instance.getEObjByName( "unknown_13" )->isCollisionEnabled() )
      {
        // GimmickAccessor 270/271 use paired PopRanges 4329970 and 4329968.
        const Common::Vector3 landing{ 234.123f, 71.5f, -25.133f };
        warpPraetorium( player, landing, 0.446f );
        checkpointPraetorium( Stop::Transporter, landing );
      }
      else if( name == "Magitektransporter_1" )
        warpPraetorium( player, { 200.78f, 120.f, -59.999f }, -1.556f );
      return;
    }
    if( current != "Cohort" )
    {
      for( size_t i = 0; i < m_prae.lifts.size(); ++i )
      {
        const auto& shaft = Shafts[ i ];
        auto& car = m_prae.lifts[ i ];
        const bool call = name == shaft.calls[ !car.upper ];
        if( !call && name != shaft.switches[ car.upper ] )
          continue;
        if( car.due )
          return;
        const float y = shaft.center.y + ( car.upper ? shaft.rise : 0.f );
        auto aboard = [&]( const Entity::Player& member ) {
          return member.isAlive() && !member.isInCutscene() && m_instance.isPlayerBound( member.getId() ) &&
                 std::abs( member.getPos().y - y ) < 2.5f && onDeck( shaft, member.getPos() );
        };
        if( !call && !aboard( player ) )
          return;
        for( const auto& [ id, other ] : m_instance.getPlayers() )
          if( other && aboard( *other ) )
            car.passengers[ id ] = other;
        car.due = m_prae.clock + shaft.duration;
        setPraetoriumLift( i, true );
        updatePraetoriumLifts( m_prae.clock );
        return;
      }
    }
    if( current == "Nero" )
    {
      if( name == "Identificationkeyreader" )
      {
        if( m_prae.keys[ 3 ].state != Key::Used )
          announce( 2154 );
        else
        {
          rider.authorized = true;
          announce( 2155 );
        }
      }
      else if( name.rfind( "Magitekarmor", 0 ) == 0 && !m_prae.blastDoorOpen )
      {
        if( !rider.authorized )
        {
          announce( 2161 );
          return;
        }
        if( !rider.boarded )
          rider.movie = 282;
        else if( !player.getCurrentMount() )
        {
          player.setMount( Reaper );
          if( name == "Magitekarmor_2" )
            warpPraetorium( player, OuterWalk, OuterWalkFacing );
        }
      }
      return;
    }
    if( current == "Gaius" && name == "Magitekterminal_18" && !m_prae.echelonDue )
    {
      m_instance.getEObjByName( name )->setHidden( true );
      m_instance.getEObjByName( "unknown_46" )->setAnimation( 2 );
      m_prae.echelonDue = m_prae.clock + 5000;
    }
    if( current == "Ultima" && name == "PortaDecumanaentryway" )
    {
      if( m_prae.furthest >= Stop::Ultima && m_checkpoint )
      {
        movePraetorium( player, *m_checkpoint );
        return;
      }
      checkpointPraetorium( Stop::Ultima, UltimaArena );
      for( const auto& [ id, member ] : m_instance.getPlayers() )
        if( member && m_instance.isPlayerBound( id ) )
          m_prae.riders[ id ].transfer = Stop::Ultima;
    }
  }

  void Dungeon::warpPraetorium( Entity::Player& player, const Common::Vector3& landing, float facing )
  {
    player.setCondition( Common::PlayerCondition::BetweenAreas );
    Common::Service< Manager::WarpMgr >::ref().requestWarp( player, Common::WARP_TYPE_NORMAL_POS, landing, facing );
    OfflineParty::rideLift( player, landing );
  }

  void Dungeon::enterPraetoriumRange( Entity::Player& player, uint32_t range )
  {
    if( m_instance.getInstanceContentId() != 16 || m_instance.getState() != InstanceContentState::DutyInProgress ||
        !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() ||
        !player.isAlive() || player.isInCutscene() || player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
      return;
    if( range == 4301791 || range == 4301979 || range == 4301988 )
    {
      if( m_step < m_steps.size() && m_steps[ m_step ].encounters.front() == "Colossus" &&
          std::abs( player.getPos().y - 156.f ) < 12.f )
        startPraetoriumBreach( range == 4301791 ? 0 : range == 4301979 ? 2 : 3 );
      return;
    }
    const bool down = range == 4305225;
    // Keep the passage available to riders still catching up after the blast.
    if( ( !down && range != 4322610 ) || !m_prae.bulkheadOpen )
      return;
    const auto offset = player.getPos() - Common::Vector3{ 134.f, down ? 23.982f : -101.429f, 0.f };
    if( std::abs( offset.y ) > 4.f || std::hypot( offset.x, offset.z ) > 5.f ||
        m_prae.riders[ player.getId() ].movie )
      return;
    m_instance.sendEventLogMessage( player, m_instance, down ? 2156 : 2157 );
    if( down )
      checkpointPraetorium( Praetorium::Stop::Research, Research );
    warpPraetorium( player, down ? Research : Common::Vector3{ 145.349f, 22.f, -0.307f }, down ? -1.561f : 1.597f );
  }

  void Dungeon::setPraetoriumLift( size_t index, bool enabled )
  {
    const auto& car = m_prae.lifts[ index ];
    const auto& shaft = Shafts[ index ];
    m_instance.getEObjByName( shaft.platform )->setAnimation( car.due ? ( car.upper ? 2 : 1 ) : ( car.upper ? 4 : 8 ) );
    for( unsigned floor = 0; floor < 2; ++floor )
    {
      const bool docked = enabled && floor == static_cast< unsigned >( car.upper ) && !car.due;
      auto gate = m_instance.getEObjByName( shaft.gates[ floor ] );
      const auto state = docked ? eDoorState::Open : eDoorState::Closed;
      if( gate->getState() != state )
        gate->setState( state );
      gate->setBarrier( !docked );
      m_instance.getEObjByName( shaft.switches[ floor ] )->setHidden( !docked );
      m_instance.getEObjByName( shaft.calls[ floor ] )->setHidden( !enabled || car.due || docked );
    }
  }

  void Dungeon::updatePraetoriumLifts( uint64_t now )
  {
    for( size_t i = 0; i < m_prae.lifts.size(); ++i )
    {
      auto& car = m_prae.lifts[ i ];
      if( !car.due )
        continue;
      const auto& shaft = Shafts[ i ];
      const bool arrived = now >= car.due;
      const float t = arrived ? 1.f : 1.f - float( car.due - now ) / shaft.duration;
      auto center = shaft.center;
      center.y += shaft.rise * ( car.upper ? 1.f - t : t );
      if( arrived )
      {
        car.upper = !car.upper;
        car.due = 0;
        setPraetoriumLift( i, true );
      }
      for( auto it = car.passengers.begin(); it != car.passengers.end(); )
      {
        auto member = it->second.lock();
        if( !member || !member->isAlive() || !m_instance.isPlayerBound( it->first ) ||
            member->getTerritoryId() != m_instance.getGuId() || !onDeck( shaft, member->getPos() ) )
        {
          if( member )
          {
            OfflineParty::endLift( *member );
            if( member->isAlive() && member->getTerritoryId() == m_instance.getGuId() )
              OfflineParty::rideLift( *member, member->getPos() );
          }
          it = car.passengers.erase( it );
          continue;
        }
        if( !arrived )
        {
          // Follow client-reported height when available, otherwise interpolate for stationary clients.
          auto position = center;
          const float start = shaft.center.y + ( car.upper ? shaft.rise : 0.f );
          const float actual = member->getPos().y;
          if( std::abs( actual - start ) > 1.f && std::abs( actual - center.y ) < 5.f )
            position.y = actual;
          OfflineParty::carryLift( *member, position );
        }
        else
        {
          auto landing = member->getPos();
          if( std::abs( landing.y - center.y ) > 1.f )
          {
            landing.y = center.y;
            member->setPos( landing, true, true );
          }
          OfflineParty::rideLift( *member, landing );
          if( ( i == 0 && !car.upper ) || ( i == 1 && car.upper ) )
            // Respawn on solid ground even if someone calls the cabin back.
            checkpointPraetorium( i == 0 ? Praetorium::Stop::Reader : Praetorium::Stop::Bay,
                                  i == 0 ? Common::Vector3{ 163.f, 46.f, 4.f } : Common::Vector3{ 145.f, 102.f, -39.f } );
        }
        ++it;
      }
      if( arrived )
        car.passengers.clear();
    }
  }

  void Dungeon::updatePraetorium( uint64_t now )
  {
    using Stop = Praetorium::Stop;
    // Create the pickup at the death position. Moving a hidden EObj before
    // revealing it leaves the 3.3 client targeting its original coordinates.
    if( m_step < m_steps.size() )
    {
      const auto& current = m_steps[ m_step ].encounters.front();
      // The patrol can be pulled away from the Central Hall door. Keep its
      // identity across corpse removal, just like the key carriers below.
      if( !( m_instance.getDirectorVar( 0 ) & 2 ) )
      {
        if( !m_prae.hallGuard )
          m_prae.hallGuard = m_instance.getActiveBNpcByLayoutId( 4323533 );
        if( current == "Nero" && m_prae.hallGuard && !m_prae.hallGuard->isAlive() )
        {
          auto gate = m_instance.getEObjByName( "unknown_36" );
          // q4_gate2 has no collision transitions. Release its client barrier
          // as well as the server obstacle, including for later arrivals.
          gate->setAnimation( 2 );
          gate->setBarrier( false );
          m_instance.setVar( 0, m_instance.getDirectorVar( 0 ) | 2 ); // Laboratorium Primum
          m_prae.hallGuard.reset();
        }
      }
      for( size_t i = 0; i < m_prae.keys.size(); ++i )
      {
        auto& key = m_prae.keys[ i ];
        const auto& lock = Locks[ i ];
        if( key.state != Praetorium::Key::Waiting ||
            ( current != lock.encounter && current != "Cohort" && current != "Colossus" ) )
          continue;
        // Hold the actor even if it dies before the party changes floors.
        if( !key.carrier )
          key.carrier = m_instance.getActiveBNpcByLayoutId( lock.soldier );
        if( current != lock.encounter || !key.carrier || key.carrier->isAlive() )
          continue;
        m_instance.addEObj( lock.pickup, lock.base, 0, lock.layout, 4, key.carrier->getPos(), 1.f, 0.f, 0 );
        key.state = Praetorium::Key::Dropped;
        key.carrier.reset();
        if( !m_instance.getPlayers().empty() )
          m_instance.sendEventLogMessage( *m_instance.getPlayers().begin()->second, m_instance, 2151 );
      }
    }
    m_prae.clock = now;
    for( size_t i = 0; i < m_prae.breachDue.size(); ++i )
    {
      auto& due = m_prae.breachDue[ i ];
      if( !due || now < due )
        continue;
      due = 0;
      m_instance.getEObjByName( Breaches[ i ] )->setAnimation( 4 );
      if( i == 3 )
        m_instance.getEObjByName( "sgpl_w_transparent06" )->setBarrier( false );
    }
    if( m_prae.deckGateDue && now >= m_prae.deckGateDue )
    {
      m_prae.deckGateDue = 0;
      auto gate = m_instance.getEObjByName( "unknown_13" );
      gate->setAnimation( 8 ); // opened, including on re-entry
      gate->setCollisionEnabled( false );
      m_instance.getEObjByName( "sgpl_w_transparent04" )->setBarrier( false );
    }
    updatePraetoriumLifts( now );
    if( m_prae.echelonDue && now >= m_prae.echelonDue )
    {
      m_prae.echelonDue = 0;
      m_instance.getEObjByName( "unknown_10" )->setAnimation( 1 );
      m_prae.loopDue = now + 5000;
      checkpointPraetorium( Stop::Gaius, GaiusArena );
      for( const auto& [ id, member ] : m_instance.getPlayers() )
        if( member && m_instance.isPlayerBound( id ) )
          m_prae.riders[ id ].transfer = Stop::Gaius;
    }
    if( m_prae.loopDue && now >= m_prae.loopDue )
    {
      m_prae.loopDue = 0;
      m_instance.getEObjByName( "unknown_10" )->setAnimation( 4 );
    }

    auto& duty = m_prae;
    if( !duty.bulkheadOpen && duty.bulkhead && !duty.bulkhead->isAlive() )
    {
      duty.bulkheadOpen = true;
      startPraetoriumBreach( 4 );
      m_instance.getEObjByName( "unknown_35" )->setCollisionEnabled( false );
      checkpointPraetorium( Praetorium::Stop::Bulkhead, ResearchLift );
      m_instance.getEObjByName( "Shortcut_7" )->setHidden( false );
    }
    if( !duty.blastDoorOpen && duty.blastDoor && !duty.blastDoor->isAlive() )
    {
      duty.blastDoorOpen = true;
      startPraetoriumBreach( 5 );
      m_instance.getEObjByName( "unknown_43" )->setCollisionEnabled( false );
      openResearchDoor( m_instance, "unknown_45" );
      checkpointPraetorium( Praetorium::Stop::Nero, NeroEntrance );
      for( auto& [ id, player ] : m_instance.getPlayers() )
        if( player && player->isAlive() && m_instance.isPlayerBound( id ) )
        {
          if( player->getCurrentMount() == Reaper )
            player->setMount( 0 );
          duty.riders[ id ].movie = 392;
          duty.riders[ id ].playing = false;
        }
    }

    for( const auto& [ id, player ] : m_instance.getPlayers() )
    {
      if( !player || !m_instance.isPlayerBound( id ) )
        continue;
      auto& state = duty.riders[ id ];
      if( !player->isAlive() )
      {
        if( player->getCurrentMount() == Reaper )
          player->setMount( 0 );
        state.movie = 0;
        state.playing = false;
        continue;
      }
      if( state.transfer != Stop::Start && !state.movie && m_instance.canViewDutyMovie( *player ) )
      {
        // A delayed viewer may have missed an entire encounter. Use the latest safe landing.
        if( m_checkpoint && duty.furthest >= state.transfer )
          movePraetorium( *player, *m_checkpoint );
        state.transfer = Stop::Start;
      }
      if( !state.movie || !m_instance.canViewDutyMovie( *player ) )
        continue;
      if( !state.playing )
      {
        m_instance.playDutyMovie( *player, state.movie, 173, true );
        state.playing = true;
        continue;
      }
      // Scene 3 has returned and the director event is no longer occupied.
      const auto finished = state.movie;
      state.movie = 0;
      state.playing = false;
      if( finished == 282 && state.authorized && !duty.blastDoorOpen )
      {
        state.boarded = true;
        if( !( m_instance.getDirectorVar( 0 ) & 4 ) )
        {
          m_instance.setVar( 0, m_instance.getDirectorVar( 0 ) | 4 ); // first successful boarding
          for( auto name : { "unknown_29", "unknown_30" } )
          {
            auto gate = m_instance.getEObjByName( name );
            gate->setState( eDoorState::Open );
            gate->setAnimation( 2 ); // q4_gate2: opened
            gate->setHideMask( 7 );
            gate->setBarrier( false );
          }
        }
        player->setMount( Reaper );
        warpPraetorium( *player, OuterWalk, OuterWalkFacing );
      }
      // The blast door, Nero and the Echelon console share a walkable floor.
      // Only the Gaius departure scene changes maps here.
      if( finished == 374 && m_checkpoint )
      {
        movePraetorium( *player, *m_checkpoint );
        state.transfer = Stop::Start;
      }
    }

    // The fixed arms alternate their left and right Clearout casts.
    for( size_t i = 0; i < duty.arms.size(); ++i )
    {
      auto& arm = duty.arms[ i ];
      if( !arm->isAlive() )
      {
        if( m_instance.getEObjByName( Breaches[ 6 + i ] )->getAnimation() == 1 )
        {
          startPraetoriumBreach( 6 + i );
          if( i < 2 || ( !duty.arms[ 2 ]->isAlive() && !duty.arms[ 3 ]->isAlive() ) )
            m_instance.getEObjByName( ArmBarriers[ i < 2 ? i : 2 ] )->setBarrier( false );
        }
        continue;
      }
      if( arm->getCurrentAction() || now < duty.nextSweep[ arm->getLayoutId() ] )
        continue;
      for( const auto& [ id, player ] : m_instance.getPlayers() )
        if( player && player->isAlive() && !player->isInCutscene() && m_instance.isPlayerBound( id ) &&
            Common::Util::distance( arm->getPos(), player->getPos() ) < 12.f )
        {
          auto& right = duty.right[ arm->getLayoutId() ];
          auto& actions = Common::Service< Manager::ActionMgr >::ref();
          if( actions.handleTargetedAction( *arm, right ? 1206 : 1205, player->getId(), 0, 170 ) )
            right = !right;
          duty.nextSweep[ arm->getLayoutId() ] = now + 6500;
          break;
        }
    }

    // Battle cues for Gaius, the two Ultima Weapon phases and Lahabrea.
    // State follows the active boss, so wipes and retries start over.
    struct Cue { uint32_t row, name; uint8_t hp; uint64_t at; };
    static constexpr Cue gaiusCues[] = {
      { 4016, 2136, 0, 0 }, { 4017, 2136, 55, 0 }, { 4018, 2136, 20, 0 }
    };
    static constexpr Cue ultimaCues[] = {
      { 4019, 2136, 0, 0 }, { 4020, 2183, 0, 18000 }, { 4021, 2183, 0, 26000 },
      { 4022, 2136, 0, 66000 }, { 4023, 2136, 60, 0 }, { 4024, 2136, 54, 0 },
      { 4025, 2136, 33, 0 }, { 4026, 2136, 24, 0 }, { 4027, 2136, 12, 0 }
    };
    static constexpr Cue rebornCues[] = {
      { 4028, 2136, 0, 0 }, { 4029, 2136, 0, 8000 },
      { 4030, 2136, 50, 0 }, { 4031, 2136, 40, 0 }
    };
    static constexpr Cue lahabreaCues[] = {
      { 4038, 2143, 0, 0 }, { 4039, 2143, 0, 10000 }, { 4040, 2143, 0, 16000 },
      { 4041, 2183, 0, 24000 }, { 4042, 2183, 0, 29000 }, { 4043, 2183, 0, 34000 }
    };

    auto& cues = m_praeCues;
    if( m_step >= m_steps.size() || m_steps[ m_step ].encounters.empty() )
    {
      cues = {};
      return;
    }
    const auto& key = m_steps[ m_step ].encounters.front();
    auto fight = m_instance.getEncounter( key );
    const uint32_t layout = key == "Gaius" ? 4305650 : key == "Ultima" ? 4305689 :
                            key == "UltimaReborn" ? 4305719 : key == "Lahabrea" ? 4305720 : 0;
    auto boss = layout && fight ? fight->getBNpc( layout ) : nullptr;
    if( !boss || !boss->isAlive() || fight->getStatus() != Encounter::EncounterStatus::ACTIVE )
    {
      cues = {};
      return;
    }
    if( cues.bossId != boss->getId() )
    {
      cues = {};
      cues.bossId = boss->getId();
      cues.start = now;
    }

    auto speak = [&]( uint32_t row, uint32_t name, uint32_t duration ) {
      for( const auto& [ id, player ] : m_instance.getPlayers() )
        if( player && m_instance.isPlayerBound( id ) && player->isAlive() && !player->isInCutscene() &&
            !player->hasCondition( Common::PlayerCondition::BetweenAreas ) )
        {
          Manager::PlayerMgr::sendBattleTalk( *player, row, m_instance.getDirectorId(), 2, name, boss->getId(), duration );
          cues.last = now;
        }
    };
    // Only the active 30-second Ultima cast owns the detonation warnings.
    auto cast = boss->getCurrentAction();
    if( layout == 4305719 && cast && cast->getId() == 1193 && !cast->isInterrupted() )
    {
      const auto remaining = ( cast->getCastTimeRest() + 999 ) / 1000;
      const uint32_t row = remaining > 26 ? 4037 : remaining > 20 ? 4032 :
                           remaining > 10 ? 4044 : remaining > 5 ? 4045 : 4051 - remaining;
      if( remaining && cues.lastRow != row && ( !cues.last || now >= cues.last + 900 ) )
      {
        speak( row, row == 4037 ? 2143 : 2136, remaining <= 5 ? 900 : 3500 );
        cues.lastRow = row;
      }
      return;
    }
    if( cues.last && now < cues.last + 4000 )
      return;

    auto play = [&]( const auto& lines ) {
      // If the party burns through two thresholds, play only the latest cue.
      for( size_t i = std::size( lines ); i > cues.next; --i )
      {
        const auto& cue = lines[ i - 1 ];
        if( now < cues.start + cue.at || ( cue.hp && 100ULL * boss->getHp() > uint64_t( cue.hp ) * boss->getMaxHp() ) )
          continue;
        speak( cue.row, cue.name, 4000 );
        if( cues.last == now )
          cues.next = i;
        break;
      }
    };
    if( layout == 4305650 ) play( gaiusCues );
    else if( layout == 4305689 ) play( ultimaCues );
    else if( layout == 4305719 ) play( rebornCues );
    else play( lahabreaCues );
  }

  bool Dungeon::firePraetoriumWeapon( Entity::Player& player, uint32_t action, const Common::Vector3& aim, uint32_t requestId )
  {
    if( m_instance.getInstanceContentId() != 16 || m_instance.getState() != InstanceContentState::DutyInProgress ||
        !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() ||
        !player.isAlive() || player.isInCutscene() || player.hasAction() || player.getCurrentMount() != Reaper ||
        m_step >= m_steps.size() || m_steps[ m_step ].encounters.front() != "Nero" ||
        ( action != Cannon && action != Photon ) || m_prae.blastDoorOpen )
      return false;
    auto& rider = m_prae.riders[ player.getId() ];
    if( !rider.authorized || !rider.boarded || rider.movie || m_prae.clock < rider.nextShot )
      return false;
    if( !resolvePraetoriumShot( player, action, aim, requestId, nullptr ) )
      return false;
    rider.nextShot = m_prae.clock + ( action == Cannon ? 1500 : 2500 );
    return true;
  }

  uint32_t Dungeon::firePraetoriumCompanionWeapon( Entity::Player& owner, Entity::Player& member, Entity::BNpc& target )
  {
    const auto rider = m_prae.riders.find( owner.getId() );
    if( m_instance.getInstanceContentId() != 16 || m_instance.getState() != InstanceContentState::DutyInProgress ||
        !m_instance.isPlayerBound( owner.getId() ) || owner.getTerritoryId() != m_instance.getGuId() ||
        member.getTerritoryId() != owner.getTerritoryId() || member.getCurrentMount() != Reaper ||
        owner.getCurrentMount() != Reaper || !owner.isAlive() || !member.isAlive() || owner.isInCutscene() ||
        owner.hasCondition( Common::PlayerCondition::BetweenAreas ) || m_prae.blastDoorOpen ||
        rider == m_prae.riders.end() || !rider->second.boarded || rider->second.movie )
      return 0;
    const auto d = target.getPos() - member.getPos();
    if( std::abs( d.y ) > 4.f )
      return 0;
    const auto dx = std::sin( member.getRot() );
    const auto dz = std::cos( member.getRot() );
    const auto forward = d.x * dx + d.z * dz;
    const auto action = forward >= 0.f && forward <= 10.f && std::abs( d.x * dz - d.z * dx ) <= 1.f ? Photon : Cannon;
    if( !resolvePraetoriumShot( member, action, target.getPos(), 0, &target ) )
      return 0;
    return action == Photon ? 2500 : 1500;
  }

  bool Dungeon::resolvePraetoriumShot( Entity::Player& player, uint32_t action, const Common::Vector3& aim,
                                       uint32_t requestId, const Entity::BNpc* target )
  {
    const auto origin = player.getPos();
    if( action == Cannon && !( Common::Util::distance( origin, aim ) <= 30.f ) )
      return false;
    const auto pos = action == Cannon ? aim : origin;
    const auto dx = std::sin( player.getRot() );
    const auto dz = std::cos( player.getRot() );
    Action::ActionResultBuilder shot( player.getAsPlayer(), action, 0.f, m_instance.getNextActionResultId(), requestId );
    shot.setCastPosition( pos, player.getRotUInt16() );
    std::vector< Entity::CharaPtr > hits;
    for( const auto& [ id, npc ] : m_instance.getBNpcs() )
    {
      if( !npc || !npc->isAlive() || npc->hasFlag( Entity::Untargetable | Entity::Invisible ) ||
          npc->getBoundEncounterId() || npc->getBNpcType() != Common::Enemy )
        continue;
      const auto base = npc->getBNpcBaseId();
      if( !( ( base >= 1951 && base <= 1957 ) || base == 1966 || base == 1967 || ( base >= 1969 && base <= 1971 ) ||
             ( base >= 2251 && base <= 2253 ) ) || ( base == 1970 && !m_prae.bulkheadOpen ) )
        continue;
      const auto d = npc->getPos() - pos;
      const auto forward = d.x * dx + d.z * dz;
      if( action == Cannon ? Common::Util::distance( npc->getPos(), pos ) > 6.f :
          std::abs( d.y ) > 4.f || forward < 0.f || forward > 10.f || std::abs( d.x * dz - d.z * dx ) > 1.f )
        continue;
      if( target && npc.get() != target && ( npc == m_prae.bulkhead || npc == m_prae.blastDoor ) )
        continue;
      if( target && !player.canResolveAction( *npc ) )
        continue;
      hits.push_back( npc );
    }
    if( target && std::none_of( hits.begin(), hits.end(), [target]( const auto& hit ) { return hit.get() == target; } ) )
      return false;
    if( !hits.empty() )
      shot.setMainTarget( target ? target->getId() : hits.front()->getId() );
    for( auto& hit : hits )
      shot.fixedDamage( hit, action == Cannon ? 4500 : 3000 );
    shot.sendActionResults( hits );
    return true;
  }
}
