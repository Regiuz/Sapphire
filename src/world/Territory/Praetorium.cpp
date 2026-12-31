#include "Dungeon.h"
#include "InstanceContent.h"

#include <Action/ActionResultBuilder.h>
#include <Actor/BNpc.h>
#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Manager/ActionMgr.h>
#include <Manager/WarpMgr.h>
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <xiv_offline/OfflineParty.h>

#include <cmath>

namespace Sapphire::World
{
  namespace
  {
    constexpr uint32_t Reaper = 17; // MountAction 3. Mount 6 has the cosmetic weapons.
    constexpr uint32_t Cannon = 1128;
    constexpr uint32_t Photon = 1129;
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
    const Common::Vector3 GaiusArena{ -562.f, -268.f, 220.f };
    const Common::Vector3 UltimaArena{ -773.f, -399.93f, -600.f };
    const Common::Vector3 ResearchLift{ 145.f, 22.f, 7.f };
    const Common::Vector3 NeroEntrance{ -123.f, -104.f, 0.f };
    const Common::Vector3 GaiusLift{ -235.f, -104.f, -17.f };
    const Common::Vector3 Research{ 127.105f, -102.7004f, 0.175f };
    const Common::Vector3 Porta{ -788.f, -344.f, 0.f };
  }

  void Dungeon::initPraetorium()
  {
    m_prae.lifts[ 0 ].upper = true;
    for( size_t i = 0; i < m_prae.lifts.size(); ++i )
      setPraetoriumLift( i, false );
    m_instance.getEObjByName( "unknown_46" )->setAnimation( 1 );
    // Retries use the same battlefield. Only reveal controls for unlocked floors.
    for( auto name : { "Shortcut_1", "Shortcut_2", "Shortcut_3", "Shortcut_4", "Shortcut_5",
                       "Shortcut_6", "Shortcut_7", "Magitekarmor", "Magitekarmor_1", "Magitekarmor_2",
                       "Magitekarmor_3", "Imperialidentificationkey_3", "Identificationkeyreader",
                       "Magitekterminal_18", "PortaDecumanaentryway" } )
      m_instance.getEObjByName( name )->setHidden( true );
    m_instance.getEObjByName( "Magitekterminal_5" )->setState( 10 );
    for( auto name : { "unknown_13", "unknown_27", "unknown_34", "unknown_35", "unknown_43" } )
      m_instance.getEObjByName( name )->setBarrier( true );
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
    if( cleared == "Colossus" || cleared == "Nero" )
      for( size_t i = 0; i < m_prae.lifts.size(); ++i )
      {
        auto& car = m_prae.lifts[ i ];
        for( auto& [ id, weak ] : car.passengers )
          if( auto rider = weak.lock() )
            OfflineParty::endLift( *rider );
        car.passengers.clear();
        car.due = 0;
        setPraetoriumLift( i, cleared == "Colossus" );
      }
    auto show = [ & ]( const char* name ) { m_instance.getEObjByName( name )->setHidden( false ); };
    if( cleared == "Cohort" )
      m_instance.getEObjByName( "Magitekterminal_5" )->setState( 11 );
    if( cleared == "Colossus" )
    {
      m_prae.key = false;
      show( "Imperialidentificationkey_3" );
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
      show( "Magitekterminal_18" );
      show( "Shortcut_2" );
      checkpointPraetorium( Stop::Lift, GaiusLift );
      show( "Shortcut_6" );
      for( auto name : { "Magitekarmor", "Magitekarmor_1", "Magitekarmor_2", "Magitekarmor_3" } )
        m_instance.getEObjByName( name )->setHidden( true );
      for( auto& arm : m_prae.arms )
        if( arm->isAlive() )
          m_instance.removeActor( arm );
      m_prae.arms.clear();
    }
    if( cleared == "Gaius" )
    {
      m_prae.echelonDue = m_prae.loopDue = 0;
      m_instance.getEObjByName( "unknown_10" )->setAnimation( 2 );
      m_instance.getEObjByName( "sgbg_w1d5_q6_lift2" )->setAnimation( 8 );
      show( "PortaDecumanaentryway" );
      show( "Shortcut_1" );
      checkpointPraetorium( Stop::Porta, Porta );
    }
    if( cleared == "Ultima" )
    {
      // The route has already checkpointed the burning arena.
      m_prae.furthest = Stop::Reborn;
      for( auto name : { "Shortcut_3", "Shortcut_4", "Shortcut_5" } )
        show( name );
    }

    if( cleared == "Nero" || cleared == "Gaius" )
      for( const auto& [ id, viewer ] : m_instance.getPlayers() )
        if( viewer && m_instance.isPlayerBound( id ) && viewer->isAlive() )
        {
          auto& state = m_prae.riders[ id ];
          state.movie = cleared == "Nero" ? 284 : 374;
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
    player.setPos( position, true, true );
    OfflineParty::rideLift( player, position );
  }

  void Dungeon::interactPraetorium( Entity::Player& player, const std::string& name )
  {
    auto& rider = m_prae.riders[ player.getId() ];
    if( rider.movie || rider.transfer != Praetorium::Stop::Start || player.isInCutscene() )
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
    auto travel = [ & ]( const Common::Vector3& pos, Stop stop ) {
      movePraetorium( player, pos );
      checkpointPraetorium( stop, pos );
    };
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
      else if( name == "Imperialidentificationkey" )
        m_prae.key = true;
      else if( name == "Magitekterminal_4" && m_prae.key )
      {
        auto gate = m_instance.getEObjByName( "unknown_13" );
        // A second use regroups companions across the disconnected upper ramp.
        if( !gate->isCollisionEnabled() )
          movePraetorium( player, { 204.f, 120.f, -58.f } );
        else
          gate->setBarrier( false );
      }
      else if( name == "Magitektransporter" && !m_instance.getEObjByName( "unknown_13" )->isCollisionEnabled() )
        travel( { 234.123f, 71.5f, -25.133f }, Stop::Transporter );
      else if( name == "Magitektransporter_1" )
        travel( { 200.78f, 120.f, -60.f }, Stop::Start );
      else if( name == "Imperialidentificationkey_1" )
        m_prae.northKey = true;
      else if( name == "Imperialidentificationkey_2" )
        m_prae.southKey = true;
      else if( name == "Magitekterminal_7" && m_prae.northKey )
        m_instance.getEObjByName( "unknown_23" )->setBarrier( false );
      else if( name == "Magitekterminal_8" && m_prae.southKey )
      {
        m_instance.getEObjByName( "unknown_27" )->setBarrier( false );
        travel( { 212.f, 76.f, 0.f }, Stop::Command );
      }
      return;
    }
    if( current == "Nero" )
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
      if( name == "Imperialidentificationkey_3" )
      {
        m_prae.key = true;
        m_instance.getEObjByName( name )->setHidden( true );
      }
      else if( name == "Magitekterminal_16" && m_prae.key )
        m_instance.getEObjByName( "unknown_34" )->setBarrier( false );
      else if( name == "Identificationkeyreader" && m_prae.key )
        rider.authorized = true;
      else if( name.rfind( "Magitekarmor", 0 ) == 0 && rider.authorized && !m_prae.blastDoorOpen )
      {
        if( !rider.boarded )
          rider.movie = 281;
        else if( !player.getCurrentMount() )
          player.setMount( Reaper );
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
      if( m_prae.furthest >= Stop::Ultima )
      {
        movePraetorium( player, UltimaArena );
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
    Common::Service< Manager::WarpMgr >::ref().requestWarp( player, Common::WARP_TYPE_NORMAL_POS, landing, facing );
    OfflineParty::rideLift( player, landing );
  }

  void Dungeon::enterPraetoriumRange( Entity::Player& player, uint32_t range )
  {
    const bool down = range == 4305225;
    if( ( !down && range != 4322610 ) || m_instance.getInstanceContentId() != 16 ||
        m_instance.getState() != InstanceContentState::DutyInProgress || !m_prae.bulkheadOpen || m_prae.blastDoorOpen ||
        !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() ||
        !player.isAlive() || player.isInCutscene() || player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
      return;
    const auto offset = player.getPos() - Common::Vector3{ 134.f, down ? 23.982f : -101.429f, 0.f };
    if( std::abs( offset.y ) > 4.f || std::hypot( offset.x, offset.z ) > 5.f ||
        m_prae.riders[ player.getId() ].movie )
      return;
    m_instance.sendEventLogMessage( player, m_instance, down ? 2156 : 2157 );
    if( down )
      checkpointPraetorium( Praetorium::Stop::Research, Research );
    warpPraetorium( player, down ? Research : Common::Vector3{ 145.349f, 22.f, -0.307f }, down ? -1.561f : 0.f );
  }

  void Dungeon::setPraetoriumLift( size_t index, bool enabled )
  {
    const auto& car = m_prae.lifts[ index ];
    const auto& shaft = Shafts[ index ];
    m_instance.getEObjByName( shaft.platform )->setAnimation( car.due ? ( car.upper ? 2 : 1 ) : ( car.upper ? 4 : 8 ) );
    for( unsigned floor = 0; floor < 2; ++floor )
    {
      const bool docked = floor == static_cast< unsigned >( car.upper ) && !car.due;
      m_instance.getEObjByName( shaft.gates[ floor ] )->setBarrier( !docked );
      m_instance.getEObjByName( shaft.switches[ floor ] )->setHidden( !enabled || !docked );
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
    m_prae.clock = now;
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
      m_instance.getEObjByName( "unknown_35" )->setBarrier( false );
      checkpointPraetorium( Praetorium::Stop::Bulkhead, ResearchLift );
      m_instance.getEObjByName( "Shortcut_7" )->setHidden( false );
    }
    if( !duty.blastDoorOpen && duty.blastDoor && !duty.blastDoor->isAlive() )
    {
      duty.blastDoorOpen = true;
      m_instance.getEObjByName( "unknown_43" )->setBarrier( false );
      checkpointPraetorium( Praetorium::Stop::Nero, NeroEntrance );
      for( auto& [ id, player ] : m_instance.getPlayers() )
        if( player && player->isAlive() && m_instance.isPlayerBound( id ) )
        {
          if( player->getCurrentMount() == Reaper )
            player->setMount( 0 );
          duty.riders[ id ].movie = 282;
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
      if( finished == 281 && state.authorized && !duty.blastDoorOpen )
      {
        state.boarded = true;
        player->setMount( Reaper );
      }
      // Regroup on the far side of the rubble after the scene has returned.
      if( finished == 282 && duty.furthest == Praetorium::Stop::Nero )
        movePraetorium( *player, NeroEntrance );
      if( finished == 284 && duty.furthest == Praetorium::Stop::Lift )
        movePraetorium( *player, GaiusLift );
      if( finished == 374 && m_checkpoint )
      {
        movePraetorium( *player, *m_checkpoint );
        state.transfer = Stop::Start;
      }
    }

    // The fixed arms alternate their left and right Clearout casts.
    for( auto& arm : duty.arms )
    {
      if( !arm->isAlive() || arm->getCurrentAction() || now < duty.nextSweep[ arm->getLayoutId() ] )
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
      if( !( ( base >= 1951 && base <= 1957 ) || base == 1966 || ( base >= 1969 && base <= 1971 ) ||
             ( base >= 2251 && base <= 2253 ) ) || ( base == 1970 && !m_prae.bulkheadOpen ) )
        continue;
      const auto d = npc->getPos() - pos;
      const auto forward = d.x * dx + d.z * dz;
      if( action == Cannon ? Common::Util::distance( npc->getPos(), pos ) > 6.f :
          std::abs( d.y ) > 4.f || forward < 0.f || forward > 10.f || std::abs( d.x * dz - d.z * dx ) > 1.f )
        continue;
      if( hits.empty() )
        shot.setMainTarget( id );
      hits.push_back( npc );
      shot.fixedDamage( hits.back(), action == Cannon ? 4500 : 3000 );
    }
    rider.nextShot = m_prae.clock + ( action == Cannon ? 1500 : 2500 );
    shot.sendActionResults( hits );
    return true;
  }
}
