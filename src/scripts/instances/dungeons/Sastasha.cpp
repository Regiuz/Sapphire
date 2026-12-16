#include <ScriptObject.h>
#include <Territory/InstanceContent.h>
#include <Random/RNGMgr.h>
#include <Util/UtilMath.h>

#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Actor/BNpc.h>

#include <Encounter/Encounter.h>
#include <Encounter/TimelinePack.h>

#include <WorldServer.h>

#include <Network/GamePacket.h>
#include <Network/GameConnection.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

#include <nlohmann/json.hpp>

#include <datReader/DatCategories/bg/lgb.h>

using namespace Sapphire;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets;
using namespace Sapphire::World::Encounter;

class Sastasha :
  public Sapphire::ScriptAPI::InstanceContentScript
{
private:
  enum Corals : int
  {
    Blue = 2000213,
    Red = 2000214,
    Green = 2000215
  };

  static constexpr uint32_t MaxSeekersPerClam = 4;
  static constexpr uint32_t SeekersPerOpening = 2;

  enum Variables : uint8_t
  {
    Coral = 0,
    CurrEncounterId = 6,
    FailedCorals,
    QuartersKey,
    GateKey,
    HoleKey,
    DennIntro,
    ClamTimerBase,
    SeekerBase = ClamTimerBase + 6,
    FirstRetreat = SeekerBase + 6 * MaxSeekersPerClam,
    SecondRetreat,
    NextEnemyUpdate
  };

  enum Sequence : uint8_t
  {
    Seq1 = 1,
    Seq2 = 3,
    Seq3 = 7,
    Seq4 = 23,
    Seq5 = 31,
    SeqFinish = 255
  };

  static constexpr auto EventActionTouch = 24;
  static constexpr auto EventActionShort = 15;


  static constexpr uint32_t ENCOUNTER_CHOPPER{ 1 };
  static constexpr uint32_t ENCOUNTER_RAMBADE{ 2 };
  static constexpr uint32_t ENCOUNTER_RAMBADE_2{ 3 };
  static constexpr uint32_t ENCOUNTER_DENN{ 4 };

  // The Cattery
  static constexpr float POPRANGE_4033741[ 4 ] = { 74.695801f, 29.641500f, -50.012428f, -0.759668f };

  // The Rambade
  static constexpr float POPRANGE_4033745[ 4 ] = { -24.229860f, 21.561069f, 51.027889f, -0.795675f };

  // The Rambade
  static constexpr float POPRANGE_4165184[ 4 ] = { -181.568298f, 6.235275f, 239.162201f, -0.795675f };

  struct Clam {
    uint32_t layoutId;
    uint32_t seekerId;
    const char* shell;
  };

  static constexpr Clam Clams[] = {
          { 3637470, 3281765, "Giantclam" },
          { 3637472, 3425506, "sgbg_s1d1_p1_shel1" },
          { 3637473, 3425507, "sgbg_s1d1_p1_shel1_1" },
          { 3637474, 3425508, "sgbg_s1d1_p1_shel1_2" },
          { 3637475, 3425509, "sgbg_s1d1_p1_shel1_3" },
          { 3637476, 3425510, "sgbg_s1d1_p1_shel1_4" } };

  struct Key {
    uint32_t guard;
    const char* object;
    const char* door;
    uint32_t item;
    uint32_t place;
    Variables acquired;
  };

  static constexpr Key Keys[] = {
          { 3981878, "Captainsquarterskey", "Captainsquarters", 2000512, 668, QuartersKey },
          { 3282344, "WaveriderGatekey", "WaveriderGate", 2000513, 671, GateKey },
          { 0, "KeytotheHole", "TheHole", 2000514, 669, HoleKey } };

  static Entity::BNpcPtr spawnEnemy( InstanceContent& instance, uint32_t layoutId, uint32_t hp = 0 )
  {
    auto pEnemy = instance.createBNpcFromLayoutIdNoPush( layoutId, 0, Common::BNpcType::Enemy );
    if( pEnemy )
    {
      if( hp )
        pEnemy->setEncounterHp( hp );
      pEnemy->resetFlags( Entity::NoRoam );
      instance.pushActor( pEnemy );
    }
    return pEnemy;
  }

  static void linkCrew( Encounter& encounter, std::initializer_list< uint32_t > layouts )
  {
    Entity::CharaPtr pTarget;
    for( auto layout : layouts )
    {
      auto pMember = encounter.getBNpc( layout );
      if( !pMember || !pMember->isAlive() )
        continue;
      pTarget = pMember->hateListGetHighest();
      if( pTarget && pTarget->isAlive() )
        break;
    }

    if( !pTarget || !pTarget->isAlive() )
      return;

    for( auto layout : layouts )
    {
      auto pMember = encounter.getBNpc( layout );
      if( pMember && pMember->isAlive() && !pMember->hateListGetHighest() )
        pMember->aggro( pTarget );
    }
  }

  static void updateRetreat( InstanceContent& instance, uint64_t tickCount, Variables timer, const char* name, uint32_t layout )
  {
    const auto deadline = instance.getCustomVar( timer );
    if( deadline && tickCount < deadline )
      return;

    auto pEncounter = instance.getEncounter( name );
    if( pEncounter->getStatus() != EncounterStatus::SUCCESS )
      return;

    if( !deadline )
    {
      // A paused cast can prevent the final HP trigger from running.
      auto pTimeline = pEncounter->getTimelinePack();
      if( !pTimeline->isPhaseActive( "Captain Madison", "Run Away" ) )
        pTimeline->requestPhaseTransition( "Captain Madison", "Run Away" );
      if( auto pCaptain = pEncounter->getBNpc( layout ) )
      {
        pCaptain->hateListClear();
        pCaptain->setState( Entity::BNpcState::Retreat );
      }
      instance.setCustomVar( timer, tickCount + 8000 );
      return;
    }

    pEncounter->removeBNpcs( true );
    instance.setCustomVar( timer, UINT64_MAX );
  }

  void updateEnemyActions( InstanceContent& instance, uint64_t tickCount )
  {
    if( tickCount < instance.getCustomVar( NextEnemyUpdate ) )
      return;

    auto& actionMgr = Common::Service< World::Manager::ActionMgr >::ref();
    instance.setCustomVar( NextEnemyUpdate, tickCount + 500 );
    for( const auto& [ id, pPlayer ] : instance.getPlayers() )
    {
      for( const auto& pActor : pPlayer->getInRangeActors() )
      {
        auto pEnemy = pActor->getAsBNpc();
        if( !pEnemy || pEnemy->getState() != Entity::BNpcState::Combat || !pEnemy->isAlive() ||
            pEnemy->hasFlag( Entity::Untargetable ) || pEnemy->getCurrentAction() )
          continue;

        // Entity IDs keep independent cooldowns even for multiple seekers from one layout.
        const auto due = instance.getCustomVar( pEnemy->getId() );
        if( tickCount < due )
          continue;

        auto pTarget = pEnemy->hateListGetHighest();
        if( !pTarget || !pTarget->isAlive() )
          continue;

        uint32_t action = 0;
        uint64_t cooldown = 8000;
        float range = 3.f;
        switch( pEnemy->getBNpcNameId() )
        {
          case 342:// Heavy Swing
            action = 31;
            break;
          case 346:// Fast Blade
            action = 9;
            break;
          case 348:// Heavy Shot
            action = 97;
            range = 20.f;
            break;
          case 1209:// Fire
            action = 966;
            cooldown = 4000;
            range = 15.f;
            break;
          case 1210:// Numbing Tendrils
            action = 588;
            cooldown = 15000;
            break;
          case 1211:// Small Claw
            action = 907;
            break;
          case 1212:// Feeding Frenzy / Gnaw
            action = pEnemy->getHpPercent() <= 50 ? 544 : 541;
            break;
          default:
            continue;
        }

        if( !due )
        {
          instance.setCustomVar( pEnemy->getId(), tickCount + cooldown / 2 );
          continue;
        }

        if( Common::Util::distance( pEnemy->getPos(), pTarget->getPos() ) > range + pEnemy->getRadius() + pTarget->getRadius() ||
            !pEnemy->isFacingTarget( *pTarget, 0.9f ) )
          continue;

        instance.setCustomVar( pEnemy->getId(), tickCount + cooldown );
        actionMgr.handleTargetedAction( *pEnemy, action, action == 544 ? pEnemy->getId() : pTarget->getId(), 0 );
      }
    }
  }

  static void stageDennIntro( InstanceContent& instance )
  {
    for( auto layout : { 4334189, 4334190 } )
    {
      auto pActor = instance.createBNpcFromLayoutIdNoPush( layout, 0, Common::BNpcType::Enemy );
      if( !pActor )
        continue;

      pActor->resetFlags( Entity::Immobile | Entity::Untargetable | Entity::AutoAttackDisabled | Entity::NoRoam );
      pActor->setInvincibilityType( Common::InvincibilityIgnoreDamage );
      instance.pushActor( pActor );
    }
  }

  static void endDennIntro( InstanceContent& instance )
  {
    if( instance.getCustomVar( DennIntro ) == 2 )
      return;

    instance.setCustomVar( DennIntro, 2 );
    for( auto layout : { 4334189, 4334190 } )
    {
      if( auto pActor = instance.getActiveBNpcByLayoutId( layout ) )
        instance.removeActor( pActor );
    }
  }

  static void initClams( InstanceContent& instance )
  {
    for( const auto& clam : Clams )
    {
      auto pClam = instance.createBNpcFromLayoutIdNoPush( clam.layoutId, 0, Common::BNpcType::Enemy );
      if( !pClam )
        continue;

      pClam->resetFlags( Entity::Immobile | Entity::NoRoam | Entity::AutoAttackDisabled | Entity::TurningDisabled | Entity::Untargetable );
      pClam->setInvincibilityType( Common::InvincibilityIgnoreDamage );
      pClam->setEncounterHp( 319 );
      pClam->createSubActors( { "Left", "Right" } );
      instance.pushActor( pClam );
      instance.getEObjByName( clam.shell )->setAnimation( 21 );
    }
  }

  static void releaseSeekers( InstanceContent& instance, Entity::BNpc& clam, uint32_t index )
  {
    // Each emitter can release one seeker per opening. Survivors occupy slots across openings.
    uint32_t released = 0;
    for( uint32_t slot = 0; slot < MaxSeekersPerClam && released < SeekersPerOpening; ++slot )
    {
      const auto var = SeekerBase + index * MaxSeekersPerClam + slot;
      auto pExisting = instance.getActiveBNpcByEntityId( static_cast< uint32_t >( instance.getCustomVar( var ) ) );
      if( pExisting && pExisting->isAlive() && pExisting->getTriggerOwnerId() == clam.getId() )
        continue;

      auto pEmitter = clam.getSubActor( released == 0 ? "Left" : "Right" );
      if( !pEmitter )
        return;

      auto pSeeker = instance.createBNpcFromLayoutIdNoPush( Clams[ index ].seekerId, 0, Common::BNpcType::Enemy, clam.getId() );
      if( !pSeeker )
        return;

      const float right = slot % 2 == 0 ? -0.6f : 0.6f;
      const float forward = slot < 2 ? 0.f : 1.f;
      pEmitter->pos = Common::Util::getOffsettedPosition( pSeeker->getSpawnPos(), clam.getRot(), right, 0.f, forward );
      pSeeker->setPos( pEmitter->pos, false );
      pSeeker->setEncounterHp( 80 );
      pSeeker->resetFlags( Entity::NoRoam );
      instance.pushActor( pSeeker );
      instance.setCustomVar( var, pSeeker->getId() );
      if( auto pTarget = clam.hateListGetHighest(); pTarget && pTarget->isAlive() )
        pSeeker->aggro( pTarget );
      ++released;
    }
  }

  static void updateClams( InstanceContent& instance, uint64_t tickCount )
  {
    for( uint32_t i = 0; i < std::size( Clams ); ++i )
    {
      const auto next = instance.getCustomVar( ClamTimerBase + i );
      if( !next )
      {
        instance.setCustomVar( ClamTimerBase + i, tickCount + 2000 + i * 750 );
        continue;
      }
      if( tickCount < next )
        continue;

      auto pClam = instance.getActiveBNpcByLayoutId( Clams[ i ].layoutId );
      if( !pClam || !pClam->isAlive() )
      {
        instance.setCustomVar( ClamTimerBase + i, UINT64_MAX );
        continue;
      }

      auto pShell = instance.getEObjByName( Clams[ i ].shell );
      if( pClam->hasFlag( Entity::Untargetable ) )
      {
        pClam->removeFlag( Entity::Untargetable );
        pClam->setInvincibilityType( Common::InvincibilityNone );
        releaseSeekers( instance, *pClam, i );
        pShell->setAnimation( 6 );
        instance.setCustomVar( ClamTimerBase + i, tickCount + 4000 );
      }
      else
      {
        pClam->setFlag( Entity::Untargetable );
        pClam->setInvincibilityType( Common::InvincibilityIgnoreDamage );
        pShell->setAnimation( 21 );
        instance.setCustomVar( ClamTimerBase + i, tickCount + 11000 );
      }
    }
  }

public:
  Sastasha() :
    Sapphire::ScriptAPI::InstanceContentScript( 4 )
  { }

  void onInit( InstanceContent& instance ) override
  {
    // Random coral
    auto& RNGMgr = Common::Service< Common::Random::RNGMgr >::ref();
    instance.setCustomVar( Coral, RNGMgr.getRandGenerator< uint32_t >( Corals::Blue, Corals::Green ).next() );

    switch( instance.getCustomVar( Coral ) )
    {
      case Corals::Blue:
        instance.addEObj( "Bloodymemo", 2000212, 0, 4072691, 4, { 320.812988f, 47.862450f, -130.776306f }, 0.600000f, -0.898762f, 0 );
        break;
      case Corals::Red:
        instance.addEObj( "Bloodymemo", 2001548, 0, 4072692, 4, { 320.812988f, 47.862450f, -130.776306f }, 0.600000f, -0.898762f, 0 );
        break;
      case Corals::Green:
        instance.addEObj( "Bloodymemo", 2001549, 0, 4072693, 4, { 320.812988f, 47.862450f, -130.776306f }, 0.600000f, -0.898762f, 0 );
        break;
    }

    Entity::EventObjectPtr pEObj;

    pEObj = instance.addEObj( "unknown_0", 2000211, 0, 3280858, 4, { 367.827087f, 47.400051f, -226.694305f }, 4.714991f, 0.000432f, 0 );

    pEObj = instance.addEObj( "Bluecoralformation", 2000213, 3668215, 3280868, 4, { 75.869797f, 35.101421f, -32.537209f }, 0.930753f, 0.000240f, 0 );
    // States -> hide (mask: 1) show (mask: 2)

    pEObj = instance.addEObj( "Redcoralformation", 2000214, 3668214, 3280879, 4, { 88.769371f, 31.135691f, -40.869640f }, 0.930753f, 0.000240f, 0 );
    // States -> hide (mask: 1) show (mask: 2)

    pEObj = instance.addEObj( "Greencoralformation", 2000215, 3668216, 3280932, 4, { 64.988159f, 33.672821f, -56.690559f }, 0.991789f, 0.000048f, 0 );
    // States -> hide (mask: 1) show (mask: 2)

    pEObj = instance.addEObj( "Inconspicuousswitch", 2000216, 3653858, 3280956, 4, { 62.907951f, 33.969521f, -31.172279f }, 1.000000f, -1.396264f, 0 );
    // States -> out (mask: 1) in (mask: 2)
    pEObj->setPermissionInvisibility( 7 );

    pEObj = instance.addEObj( "Hiddendoor", 2000217, 3653517, 3280959, 4, { 59.000000f, 32.000000f, -35.000000f }, 1.000000f, -2.007129f, 0 );
    pEObj->addCollisionBox( { 0.000000, 7.016666, 0.053328 }, { 0.000000, -0.000000, 0.000000 }, 8.800000, 7.718333, 0.738304 );
    pEObj->setCollisionEnabled( true );
    pEObj->toggleNameHidden( true );

    pEObj = instance.addEObj( "Rambadedoor", 2000225, 3653865, 3281037, 4, { -35.299999f, 24.000000f, 60.799999f }, 1.000000f, -2.007129f, 0 );
    pEObj->addCollisionBox( { 0.000000, 5.043749, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 7.260001, 5.795626, 0.300003 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "Captainsquarters", 2000227, 3687697, 3281045, 4, { -95.044670f, 20.513069f, 172.039597f }, 0.991789f, 0.000048f, 0 );
    pEObj->addCollisionBox( { 0.000000, 3.074062, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 3.715981, 3.381584, 0.490808 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "WaveriderGate", 2000231, 3655909, 3281133, 4, { -130.600006f, 16.000000f, 156.800003f }, 1.000000f, -2.007129f, 0 );
    pEObj->addCollisionBox( { 0.000000, 5.043749, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 7.260001, 5.795626, 0.300003 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "TheHole", 2000232, 3656260, 3281161, 4, { -36.000000f, 16.500000f, 163.300003f }, 1.000000f, 1.047198f, 0 );
    pEObj->addCollisionBox( { 0.000000, 5.625000, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 7.590004, 6.187500, 0.525011 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "Rambadedoor_1", 2000236, 3655908, 3281175, 4, { -190.000000f, 7.000000f, 252.000000f }, 1.000000f, -2.443461f, 0 );
    pEObj->addCollisionBox( { 0.000000, 5.043749, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 7.260001, 5.795626, 0.300003 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "sgbg_s1d1_m1_pri1", 2000235, 3656262, 3281178, 4, { -156.500000f, 8.600000f, 252.500000f }, 1.000000f, 1.134464f, 0 );
    pEObj->addCollisionBox( { 0.000000, 5.625000, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 7.590004, 6.187500, 0.525011 );
    pEObj->setCollisionEnabled( true );

    pEObj = instance.addEObj( "Exit", 2000139, 0, 3281180, 4, { -314.279114f, 5.630589f, 348.735596f }, 0.900235f, 0.000336f, 0 );
    // States -> vf_htras1_on (mask: 1) vf_htras1_of (mask: 2)

    pEObj = instance.addEObj( "Giantclam", 2000222, 4208408, 3284776, 4, { 181.170303f, 32.104599f, -128.069000f }, 0.991789f, -0.862350f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "WaveriderGatekey", 2000255, 0, 3332312, 4, { -95.515343f, 20.000000f, 177.197800f }, 1.000000f, 0.000000f, 0 );

    pEObj = instance.addEObj( "KeytotheHole", 2000256, 0, 3332313, 4, { -38.076599f, 17.232731f, 158.839401f }, 0.991760f, 1.561760f, 0 );

    pEObj = instance.addEObj( "sgbg_s1d1_p1_shel1", 2000260, 4208409, 3424283, 4, { 166.318695f, 30.735420f, -128.312103f }, 0.991789f, 0.481030f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "sgbg_s1d1_p1_shel1_1", 2000261, 4208410, 3425471, 4, { 158.800598f, 28.586321f, -76.340927f }, 0.991789f, 1.471638f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "sgbg_s1d1_p1_shel1_2", 2000262, 4208411, 3425472, 4, { 125.463402f, 29.260550f, -51.934608f }, 0.991789f, -0.375975f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "sgbg_s1d1_p1_shel1_3", 2000263, 4208412, 3425473, 4, { 126.070198f, 28.913260f, -99.908722f }, 1.000000f, 0.020540f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "sgbg_s1d1_p1_shel1_4", 2000264, 4208413, 3425474, 4, { 97.055313f, 27.081551f, -70.264381f }, 0.991789f, -0.618915f, 0 );
    // States -> vf_kai_off (mask: 1) vf_kai_on (mask: 2) vf_kai_pop (mask: 4) close_open (mask: 8) open_close (mask: 16)

    pEObj = instance.addEObj( "Unnaturalripples", 2000405, 3992454, 3741845, 4, { -301.973206f, 6.500000f, 300.029388f }, 0.991789f, 0.000048f, 0 );
    // States -> open (mask: 1) close (mask: 2) vfx_on (mask: 4) vfx_off (mask: 8)

    pEObj = instance.addEObj( "Unnaturalripples_1", 2000406, 3992452, 3741894, 4, { -302.037598f, 6.500000f, 336.047302f }, 1.000000f, 0.000000f, 0 );
    // States -> open (mask: 1) close (mask: 2) vfx_on (mask: 4) vfx_off (mask: 8)

    pEObj = instance.addEObj( "Unnaturalripples_2", 2000407, 3992449, 3741895, 4, { -338.036499f, 6.500000f, 300.206512f }, 0.991789f, 0.000048f, 0 );
    // States -> open (mask: 1) close (mask: 2) vfx_on (mask: 4) vfx_off (mask: 8)

    pEObj = instance.addEObj( "Unnaturalripples_3", 2000408, 3992453, 3741897, 4, { -337.929596f, 6.500000f, 335.975311f }, 1.000000f, 0.000000f, 0 );
    // States -> open (mask: 1) close (mask: 2) vfx_on (mask: 4) vfx_off (mask: 8)

    pEObj = instance.addEObj( "Shortcut", 2000700, 0, 4033735, 4, { 344.705688f, 43.781551f, -217.365997f }, 0.991760f, 0.000048f, 0 );
    pEObj->setPermissionInvisibility( 7 );

    pEObj = instance.addEObj( "sgvf_w_lvd_b0250", 2001504, 4323996, 4036038, 4, { 94.597588f, 26.865030f, -68.584061f }, 1.000000f, 0.000000f, 0 );
    // States -> vf_bextwall_on (mask: 1) vf_bextwall_of (mask: 2)
    pEObj->addCollisionBox( { 0.000000, 2.500000, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 15.000000, 4.000000, 0.750000 );
    pEObj->setPermissionInvisibility( 7 );

    pEObj = instance.addEObj( "sgvf_w_lvd_b0249", 2001505, 4323997, 4036039, 4, { 95.510597f, 26.620729f, -67.853653f }, 1.000000f, 0.000000f, 0 );
    // States -> vf_line_on (mask: 1) vf_line_of (mask: 2)

    pEObj = instance.addEObj( "sgbg_s1d1_m1_sht1_1", 2001539, 3653864, 4036041, 4, { -158.560898f, 8.099012f, 214.344803f }, 0.991760f, 0.000048f, 0 );
    // States -> open (mask: 1) close (mask: 2)
    pEObj->addCollisionBox( { 0.013983, 2.979504, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 3.088758, 3.731382, 0.510000 );

    pEObj = instance.addEObj( "sgvf_w_lvd_b0094_1", 2001540, 4056793, 4036043, 4, { -163.598602f, 8.026373f, 214.030106f }, 0.991760f, 0.000048f, 0 );
    // States -> vf_line_on (mask: 1) vf_line_of (mask: 2)

    pEObj = instance.addEObj( "sgpl_s1d1_bosswall", 2001508, 4236989, 4036045, 4, { -303.983612f, 5.576412f, 276.214111f }, 1.000000f, 0.000000f, 0 );
    pEObj->addCollisionBox( { 0.014000, 2.500000, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 5.250000, 4.000000, 0.750000 );
    pEObj->addCollisionBox( { 44.942101, 1.970000, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 10.500000, 4.000000, 0.750000 );

    pEObj = instance.addEObj( "sgpl_s1d1_bossline", 2001509, 4236990, 4036046, 4, { -305.302002f, 5.542851f, 275.750885f }, 1.000000f, 0.000000f, 0 );

    pEObj = instance.addEObj( "sgbg_s1d1_m1_sht1", 2001506, 3653862, 4056797, 4, { -9.239832f, 24.789940f, 35.778252f }, 0.991760f, 0.000048f, 0 );
    // States -> open (mask: 1) close (mask: 2)
    pEObj->addCollisionBox( { 0.013983, 2.979504, 0.000000 }, { 0.000000, -0.000000, 0.000000 }, 3.088758, 3.731382, 0.510000 );

    pEObj = instance.addEObj( "sgvf_w_lvd_b0094", 2001507, 4035750, 4056798, 4, { -2.841087f, 23.114571f, 38.090420f }, 0.991760f, 0.000048f, 0 );
    // States -> vf_line_on (mask: 1) vf_line_of (mask: 2)

    pEObj = instance.addEObj( "Entrance", 2000182, 4096706, 4096707, 5, { 361.881714f, 46.092751f, -225.181305f }, 1.000000f, 0.000000f, 0 );
    // States -> vf_lock_on (mask: 1) vf_lock_of (mask: 2)
    pEObj->addCollisionBox( { 0.000000, 2.000000, -3.000000 }, { 0.000000, -0.000000, 0.000000 }, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 0.009802, 2.000000, 3.000000 }, { 0.000000, -0.000000, 0.000000 }, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 3.000000, 2.000000, 0.003891 }, { -0.000000, 1.570451, 0.000000 }, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -3.000000, 2.000000, 0.010976 }, { -0.000000, 1.570451, 0.000000 }, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -2.100000, 2.000000, -2.100000 }, { 0.000000, 0.785398, 0.000000 }, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 2.100000, 2.000000, 2.100000 }, { 0.000000, 0.785398, 0.000000 }, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 2.100000, 2.000000, -2.100000 }, { 0.000000, -0.785398, 0.000000 }, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -2.100000, 2.000000, 2.100000 }, { 0.000000, -0.785398, 0.000000 }, 1.400000, 4.000000, 0.250000 );

    pEObj = instance.addEObj( "Captainsquarterskey", 2000250, 0, 4192068, 4, { -100.625000f, 15.600010f, 137.150696f }, 1.000000f, 0.000000f, 0 );

    pEObj = instance.addEObj( "sgpl_s1d1_sghit_ctrl", 2000223, 4200832, 4200772, 4, { -24.018980f, 18.475060f, 111.404900f }, 1.000000f, 0.000000f, 0 );
    pEObj->addCollisionBox( { 0.000000, 0.000000, 0.000000 }, { 0.000000, 0.000000, 0.000000 }, 1.000000, 1.000000, 1.000000 );


    for( const auto& key : Keys )
      instance.getEObjByName( key.object )->setPermissionInvisibility( 1 );
    instance.getEObjByName( "Exit" )->setPermissionInvisibility( 1 );
    initClams( instance );

    // set up encounters
    for( const auto& key : { "Chopper", "Madison", "Madison2", "Denn" } )
      instance.registerEncounterDefinition( EncounterDefinition::load( std::string( "dungeons/sastasha/" ) + key ), instance.getAsInstanceContent() );
  }

  void onUpdate( InstanceContent& instance, uint64_t tickCount ) override
  {
    if( instance.getState() == InstanceContentState::DutyFinished || instance.getState() == InstanceContentState::DutyReset )
      return;

    updateClams( instance, tickCount );
    updateEnemyActions( instance, tickCount );
    World::Encounter::EncounterPtr pEncounter = nullptr;
    auto encounterId = instance.getCustomVar( Variables::CurrEncounterId );

    switch( encounterId )
    {
      case ENCOUNTER_CHOPPER:
        pEncounter = instance.getEncounter( "Chopper" );
        break;
      case ENCOUNTER_RAMBADE:
        pEncounter = instance.getEncounter( "Madison" );
        break;
      case ENCOUNTER_RAMBADE_2:
        pEncounter = instance.getEncounter( "Madison2" );
        break;
      case ENCOUNTER_DENN:
        pEncounter = instance.getEncounter( "Denn" );
        break;
    }

    if( pEncounter )
    {
      if( pEncounter->getStatus() != EncounterStatus::SUCCESS )
      {
        if( encounterId == ENCOUNTER_RAMBADE )
          linkCrew( *pEncounter, { 3988325, 3981887, 3981888 } );
        else if( encounterId == ENCOUNTER_RAMBADE_2 )
          linkCrew( *pEncounter, { 4035056, 3978797, 3988324, 3988322, 3988323, 4087814, 4087815 } );
      }
      pEncounter->update( tickCount );

      if( encounterId == ENCOUNTER_DENN && pEncounter->getStatus() != EncounterStatus::IDLE )
        endDennIntro( instance );

      if( encounterId == ENCOUNTER_DENN && pEncounter->getStatus() == EncounterStatus::SUCCESS &&
          instance.getDirectorVar( 0 ) != SeqFinish )
        instance.setVar( 0, SeqFinish );

      if( encounterId == ENCOUNTER_RAMBADE && pEncounter->getStatus() == EncounterStatus::SUCCESS &&
          instance.getDirectorVar( 0 ) == Seq2 )
      {
        instance.setVar( 0, Seq3 );
        spawnEnemy( instance, 3981878, 994 );
        instance.getEObjByName( "KeytotheHole" )->setPermissionInvisibility( 0 );
      }

      if( encounterId == ENCOUNTER_RAMBADE_2 && pEncounter->getStatus() == EncounterStatus::SUCCESS )
      {
        instance.setCustomVar( Variables::CurrEncounterId, ENCOUNTER_DENN );
      }
    }

    updateRetreat( instance, tickCount, FirstRetreat, "Madison", 3988325 );
    updateRetreat( instance, tickCount, SecondRetreat, "Madison2", 4035056 );
  }

  void onActorDeath( InstanceContent& instance, Entity::Chara& chara ) override
  {
    if( !chara.isBattleNpc() )
      return;

    const auto layout = chara.getAsBNpc()->getLayoutId();
    for( const auto& clam : Clams )
    {
      if( layout == clam.layoutId )
        instance.getEObjByName( clam.shell )->setAnimation( 14 );
    }

    for( const auto& key : Keys )
    {
      if( key.guard && layout == key.guard && !instance.getCustomVar( key.acquired ) )
      {
        auto pKey = instance.getEObjByName( key.object );
        pKey->setPos( chara.getPos() );
        pKey->setPermissionInvisibility( 0 );
        for( const auto& [ id, pPlayer ] : instance.getPlayers() )
          instance.sendEventLogMessage( *pPlayer, instance, 2069, { chara.getAsBNpc()->getBNpcNameId(), key.item } );
      }
    }
  }

  void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
  {
    if( eobj.getPermissionInvisibility() )
      return;

    auto pInstance = instance.getAsInstanceContent();
    const auto name = eobj.getName();
    for( const auto& key : Keys )
    {
      if( name == key.object )
      {
        eventMgr().eventActionStart( player, getId(), EventActionShort, [ pInstance, key ]( Entity::Player& player, uint32_t, uint64_t ) {
            if( pInstance->getCustomVar( key.acquired ) )
              return;

            pInstance->setCustomVar( key.acquired, 1 );
            pInstance->getEObjByName( key.object )->setPermissionInvisibility( 1 );
            if( key.acquired == QuartersKey )
              pInstance->setVar( 0, Seq4 );
            else if( key.acquired == GateKey )
              pInstance->setVar( 0, Seq5 );

            pInstance->sendEventLogMessage( player, *pInstance, 2031, { key.item } ); }, nullptr, getId() );
        return;
      }

      if( name != key.door )
        continue;

      if( !instance.getCustomVar( key.acquired ) )
      {
        playerMgr().sendLogMessage( player, 2036 );
        return;
      }

      eventMgr().playScene( player, eventId, 1, HIDE_HOTBAR, { 1 },
                            [ this, pInstance, key ]( Entity::Player& player, const Event::SceneResult& result ) {
                              if( result.getResult( 0 ) != 0 )
                                return;
                              eventMgr().eventActionStart( player, getId(), EventActionTouch, [ pInstance, key ]( Entity::Player& player, uint32_t, uint64_t ) {
              auto pDoor = pInstance->getEObjByName( key.door );
              if( pDoor->getPermissionInvisibility() )
                return;

              pDoor->setCollisionEnabled( false );
              pDoor->setPermissionInvisibility( 1 );
              if( key.acquired == QuartersKey )
                spawnEnemy( *pInstance, 3282344, 1811 );
              else if( key.acquired == GateKey )
                pInstance->setCustomVar( CurrEncounterId, ENCOUNTER_RAMBADE_2 );

              pInstance->sendEventLogMessage( player, *pInstance, 2059, { key.place } ); }, nullptr, getId() );
                            } );
      return;
    }

    if( name == "Exit" && instance.getState() == InstanceContentState::DutyFinished )
    {
      playerMgr().onExitInstance( player );
      return;
    }

    if( name == "Bloodymemo" )
    {
      eventMgr().playScene( player, eventId, 1, HIDE_HOTBAR, { 1 } );
    }
    else if( name == "Bluecoralformation" || name == "Redcoralformation" || name == "Greencoralformation" )
    {
      eventMgr().playScene( player, eventId, 1, HIDE_HOTBAR, { 1 },
                            [ this, pInstance, name ]( Entity::Player& player, const Event::SceneResult& result ) {
                              if( result.getResult( 0 ) != 0 )
                                return;
                              eventMgr().eventActionStart( player, getId(), EventActionTouch, [ pInstance, name ]( Entity::Player& player, uint32_t, uint64_t ) {
              auto pCoral = pInstance->getEObjByName( name );
              if( pCoral->getPermissionInvisibility() )
                return;

              pCoral->setPermissionInvisibility( 1 );
              if( pCoral->getBaseId() != pInstance->getCustomVar( Coral ) )
              {
                auto failed = pInstance->getCustomVar( FailedCorals );
                pInstance->setCustomVar( FailedCorals, failed + 1 );
                if( auto pAurelia = spawnEnemy( *pInstance, failed ? 4217968 : 4217967 ) )
                  pAurelia->aggro( player.getAsChara() );
                return;
              }

              pInstance->getEObjByName( "Inconspicuousswitch" )->setPermissionInvisibility( 0 );
              pInstance->setVar( 0, Seq1 );
              pInstance->sendEventLogMessage( player, *pInstance, 2034, { 0, 0 } );
              for( const auto& coral : { "Bluecoralformation", "Redcoralformation", "Greencoralformation" } )
                pInstance->getEObjByName( coral )->setPermissionInvisibility( 1 ); }, nullptr, getId() );
                            } );
    }
    else if( name == "Inconspicuousswitch" )
    {
      auto pEncounter = instance.getEncounter( "Chopper" );
      if( pEncounter->getStatus() == EncounterStatus::UNINITIALIZED )
        instance.setCustomVar( CurrEncounterId, ENCOUNTER_CHOPPER );
      else if( pEncounter->getStatus() == EncounterStatus::SUCCESS )
        eventMgr().eventActionStart( player, getId(), EventActionTouch, [ pInstance ]( Entity::Player& player, uint32_t, uint64_t ) {
            if( pInstance->getDirectorVar( 0 ) != Seq1 )
              return;
            pInstance->getEObjByName( "Inconspicuousswitch" )->setPermissionInvisibility( 1 );
            auto pDoor = pInstance->getEObjByName( "Hiddendoor" );
            pDoor->setPermissionInvisibility( 7 );
            pDoor->setCollisionEnabled( false );
            pInstance->setVar( 0, Seq2 );
            pInstance->setCustomVar( CurrEncounterId, ENCOUNTER_RAMBADE );
            pInstance->sendEventLogMessage( player, *pInstance, 2064, { 0, 0 } ); }, nullptr, getId() );
      else
        playerMgr().sendLogMessage( player, 2033 );
    }
    else if( name == "Shortcut" )
    {
      eventMgr().playScene( player, eventId, 1, HIDE_HOTBAR, { 1 },
                            [ this, pInstance ]( Entity::Player& player, const Event::SceneResult& result ) {
                              if( result.getResult( 0 ) != 0 )
                                return;
                              const auto id = pInstance->getCustomVar( CurrEncounterId );
                              const auto* destination = id == ENCOUNTER_DENN ? POPRANGE_4165184 : pInstance->getDirectorVar( 0 ) >= Seq3 ? POPRANGE_4033745
                                                                                                                                         : POPRANGE_4033741;
                              warpMgr().requestWarp( player, Common::WarpType::WARP_TYPE_INSTANCE_CONTENT,
                                                     { destination[ 0 ], destination[ 1 ], destination[ 2 ] }, destination[ 3 ] );
                            } );
    }
    else if( name == "Unnaturalripples" || name == "Unnaturalripples_1" || name == "Unnaturalripples_2" || name == "Unnaturalripples_3" )
    {
      auto pEncounter = instance.getEncounter( "Denn" );
      auto pTimeline = pEncounter->getTimelinePack();
      if( !pTimeline || pEncounter->getStatus() != EncounterStatus::ACTIVE )
        return;

      if( pTimeline->isPhaseActive( name, "Bubbles" ) )
      {
        eventMgr().eventActionStart( player, getId(), EventActionTouch, [ pEncounter, pTimeline, name ]( Entity::Player&, uint32_t, uint64_t ) {
          if( pEncounter->getStatus() == EncounterStatus::ACTIVE && pEncounter->getTimelinePack() == pTimeline &&
              pTimeline->isPhaseActive( name, "Bubbles" ) )
            pTimeline->requestPhaseTransition( name, "Bubbles Interrupt" ); }, nullptr, getId() );
      }
      else
        playerMgr().sendLogMessage( player, 2039 );
    }
  }

  void onCustomVarChange( InstanceContent& instance, uint32_t var, uint64_t val ) override
  {
    if( var == Variables::CurrEncounterId )
    {
      if( val == ENCOUNTER_CHOPPER )
      {
        instance.getEncounter( "Chopper" )->init();
      }
      else if( val == ENCOUNTER_RAMBADE )
      {
        instance.getEObjByName( "Shortcut" )->setPermissionInvisibility( 0 );
        instance.getEncounter( "Madison" )->init();
        // Both groups in the Deckhands' Quarters are nonpop layouts.
        for( auto layout : { 4138739, 4142091, 4142092, 4142094, 4142095, 4142096 } )
          spawnEnemy( instance, layout, layout == 4138739 || layout == 4142094 ? 994 : 905 );
      }
      else if( val == ENCOUNTER_RAMBADE_2 )
      {
        instance.getEObjByName( "Shortcut" )->setPermissionInvisibility( 0 );
        instance.getEncounter( "Madison2" )->init();
      }
      else if( val == ENCOUNTER_DENN )
      {
        instance.getEObjByName( "Shortcut" )->setPermissionInvisibility( 0 );
        instance.getEncounter( "Denn" )->init();
        stageDennIntro( instance );
      }
    }
  }

  void onDirectorVarChange( InstanceContent& instance, uint8_t var, uint8_t val ) override
  {
    if( var == 0 && val == SeqFinish )
    {
      for( const auto name : { "Unnaturalripples", "Unnaturalripples_1", "Unnaturalripples_2", "Unnaturalripples_3" } )
        instance.getEObjByName( name )->setPermissionInvisibility( 7 );
      instance.getEObjByName( "Exit" )->setPermissionInvisibility( 0 );
      instance.setState( InstanceContentState::DutyFinished );
    }
  }

  void onLeaveTerritory( InstanceContent& instance, Entity::Player& player ) override
  {
    if( instance.getDirectorVar( 0 ) != SeqFinish )
      return;

    if( auto quest = player.getQuest( 66211 ) )
    {
      if( quest->getSeq() == 3 )
      {
        quest->setSeq( 255 );
        player.updateQuest( quest.value() );
      }
    }
    else if( auto quest = player.getQuest( 65781 ) )
    {
      if( quest->getSeq() == 3 )
      {
        quest->setSeq( 255 );
        player.updateQuest( quest.value() );
      }
    }
  }

  void onEnterEventRange( InstanceContent& instance, Entity::Player& player, const InstanceObjectCache::GimmickRect& gimmickRect ) override
  {
    if( gimmickRect.header.InstanceID != 4069552 || instance.getCustomVar( CurrEncounterId ) != ENCOUNTER_DENN ||
        instance.getCustomVar( DennIntro ) || instance.getEncounter( "Denn" )->getStatus() != EncounterStatus::IDLE )
      return;

    for( const auto& [ id, pPlayer ] : instance.getPlayers() )
    {
      if( pPlayer->hasCondition( Common::PlayerCondition::WatchingCutscene ) || pPlayer->hasCondition( Common::PlayerCondition::InNpcEvent ) )
        continue;

      instance.setCustomVar( DennIntro, 1 );
      eventMgr().eventStart( *pPlayer, pPlayer->getId(), instance.getDirectorId(), Event::EventHandler::GameProgress, 0, 0 );
      eventMgr().playScene( *pPlayer, instance.getDirectorId(), 3, CONDITION_CUTSCENE, { 175, 1, 1 },
                            [ pInstance = instance.getAsInstanceContent() ]( Entity::Player&, const Event::SceneResult& ) {
                              endDennIntro( *pInstance );
                            } );
    }
  }
};

EXPOSE_SCRIPT( Sastasha );
