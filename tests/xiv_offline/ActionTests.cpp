#include "TestSuites.h"
#include "SimulationClock.h"
#include <Network/PacketWrappers/ActorCastPacket.h>

#include <algorithm>
#include <fstream>
#include <nlohmann/json.hpp>
#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Service.h>
#include <Util/Util.h>
#include "Action/Action.h"
#include "Action/ActionResult.h"
#include "Action/ActionResultBuilder.h"
#include "Action/NpcTiming.h"
#include "AI/EnemySkills.h"
#include "Task/ActionIntegrityTask.h"
#include "Action/CommonAction.h"
#include "Script/ScriptMgr.h"
#include "StatusEffect/StatusEffect.h"
#include "Action/Resurrection.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "Manager/TaskMgr.h"
#include "Math/CalcStats.h"
#include <Network/PacketWrappers/EffectPacket.h>

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  // Force either end of a probability roll on the cast's private copy of the action data.
  class TestAction : public Action::Action
  {
  public:
    using Action::Action;

    bool setChance( uint8_t chance )
    {
      if( m_lutEntry.statuses.caster.size() != 1 || m_lutEntry.statuses.caster.front().chance != 50 )
        return false;
      m_lutEntry.statuses.caster.front().chance = chance;
      return true;
    }
  };

  // A shared action name can hide different animations (e.g. Blood Drain).
  // Only test timelines that actually specify a monster or demihuman skeleton.
  bool testEnemyTimelines()
  {
    auto& exd = Common::Service< Data::ExdData >::ref();
    std::ifstream input( "data/enemySkills.json" );
    const auto catalogue = nlohmann::json::parse( input );
    size_t checked = 0;
    for( const auto& row : catalogue.at( "profiles" ) )
    {
      const auto base = exd.getRow< Excel::BNpcBase >( row.at( "baseId" ).get< uint32_t >() );
      if( !base )
        return false;
      for( const auto& rule : row.at( "skills" ) )
      {
        const auto id = rule.at( "actionId" ).get< uint32_t >();
        const auto action = exd.getRow< Excel::Action >( id );
        if( !action )
          return false;
        if( action->data().Timeline <= 0 )
          continue;
        const auto timeline = exd.getRow< Excel::ActionTimeline >( action->data().Timeline );
        if( !timeline )
          return false;
        const auto& path = timeline->getString( timeline->data().Filename );
        if( path.size() < 13 || path.compare( 0, 7, "mon_sp/" ) || path[ 12 ] != '/' ||
            ( path[ 7 ] != 'm' && path[ 7 ] != 'd' ) )
          continue;
        const auto model = exd.getRow< Excel::ModelChara >( base->data().Model );
        if( !model || model->data().ModelType != ( path[ 7 ] == 'm' ? 3 : 2 ) ||
            model->data().SkeletonId != std::stoi( path.substr( 8, 4 ) ) )
        {
          Logger::error( "Incompatible enemy animation {} on {} action {}", path, row.at( "enemy" ).get< std::string >(), id );
          return false;
        }
        ++checked;
      }
    }
    Logger::info( "Matched {} enemy actions to model-specific timelines", checked );
    return checked != 0;
  }

  bool testEnemyCones( Entity::Player& player, Entity::BNpc& enemy )
  {
    const auto oldPos = enemy.getPos();
    const auto oldRot = enemy.getRot();
    const auto oldFacing = player.getRot();
    const auto front = player.getPos();
    const auto origin = front - Common::Vector3{ 0.f, 0.f, 2.f };
    enemy.setPos( origin, false );
    enemy.setRot( 0.f );
    AI::EnemySkills croc;
    croc.begin( 163, 1579, 1767, 0, 35 );
    croc.ready( 100, 100, 2 );
    const auto swipe = croc.ready( 10100, 100, 2 );
    if( !swipe || swipe->id != 935 )
      return false;
    TestAction tail( enemy.getAsChara(), swipe->id, 0 );
    tail.setTargetId( enemy.getId() );
    if( !tail.init( 0, &swipe->effects ) || tail.coversPosition( front ) ||
        !tail.coversPosition( origin - Common::Vector3{ 0.f, 0.f, 2.f } ) ||
        tail.coversPosition( origin + Common::Vector3{ 2.f, 0.f, 0.f } ) )
      return false;

    AI::EnemySkills basilisk;
    basilisk.begin( 170, 1593, 1617, 4270110, 38 );
    basilisk.ready( 100, 100, 2 );
    const auto gaze = basilisk.ready( 10100, 100, 2 );
    if( !gaze || gaze->id != 499 )
      return false;
    TestAction stone( enemy.getAsChara(), gaze->id, 0 );
    stone.setTargetId( enemy.getId() );
    if( !stone.init( 0, &gaze->effects ) || !stone.coversPosition( front ) )
      return false;
    auto affected = [&] {
      std::vector< Entity::CharaPtr > targets;
      stone.snapshotAffectedActors( targets );
      return std::find( targets.begin(), targets.end(), player.getAsChara() ) != targets.end();
    };
    player.face( origin );
    const bool facing = affected();
    player.setRot( 0.f );
    const bool turnedAway = affected();

    // Aim at the player, then have them cross behind the caster before the bar ends.
    // Even on a miss there is an animation to finish after the action slot clears.
    Tests::SimulationClock::Scope clock( Common::Util::getTimeMs() );
    enemy.setRot( 1.f );
    auto cast = Action::make_Action( enemy.getAsChara(), gaze->id, 0 );
    cast->setTargetId( player.getId() );
    cast->setPos( front );
    if( !cast->init( 0, &gaze->effects ) )
      return false;
    cast->setCastTime( 2000 );
    enemy.setCurrentAction( cast );
    cast->start();
    Network::Packets::WorldPackets::Server::ActorCastPacket omen( *cast );
    const auto behind = origin - Common::Vector3{ 0.f, 0.f, 2.f };
    player.setPos( behind, false );
    player.face( origin );
    const auto holdsAim = [&] {
      enemy.face( player.getPos() );
      return enemy.getRot() == omen.data().Dir && enemy.getRot() == 0.f;
    };
    clock.advance( cast->getDisplayedCastTime() );
    enemy.processActions();
    if( !enemy.hasAction() || !holdsAim() || !cast->coversPosition( front ) || cast->coversPosition( behind ) )
      return false;
    clock.advance( 301 );
    enemy.processActions();
    const auto& hits = cast->getHitCharas();
    if( enemy.hasAction() || cast->isInterrupted() || !holdsAim() ||
        std::find( hits.begin(), hits.end(), player.getAsChara() ) != hits.end() )
      return false;
    clock.advance( 599 );
    if( !holdsAim() )
      return false;
    clock.advance( 1 );
    enemy.face( behind );
    if( !enemy.isFacingTarget( player ) || enemy.isFacingLocked() )
      return false;

    // An interrupt has no result animation. It must release facing immediately.
    enemy.setCurrentAction( cast );
    cast->start();
    cast->interrupt();
    enemy.setCurrentAction( nullptr );
    enemy.face( behind );
    if( !enemy.isFacingTarget( player ) || enemy.isFacingLocked() )
      return false;
    Logger::info( "Directional cast heading through dodge, result animation and interrupt passed" );
    player.setPos( front, false );
    player.setRot( oldFacing );
    enemy.setPos( oldPos, false );
    enemy.setRot( oldRot );
    return facing && !turnedAway;
  }
}// namespace

bool Tests::testActionRules( Entity::Player& player, Entity::BNpc& target )
{
  static_assert( Action::integrityDelayMs( true, 870 ) == 590 && Action::integrityDelayMs( true, 967 ) == 839 );
  static_assert( Action::integrityDelayMs( true, 120 ) == 1068 && Action::integrityDelayMs( false, 120 ) == 300 );
  static_assert( Action::integrityDelayMs( true, 556 ) == 300 );
  static_assert( Action::integrityDelayMs( true, 720 ) == 2124 && Action::integrityDelayMs( false, 720 ) == 300 );
  static_assert( Action::integrityDelayMs( true, 722 ) == 808 && Action::integrityDelayMs( true, 510 ) == 737 );
  {
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto hp = player.getHp();
    const auto previousEncounter = target.getBoundEncounterId();
    auto hit = std::make_shared< Action::ActionResult >( target.getAsChara(), player.getAsChara() );
    hit->damage( 1, Common::TypeDamageHp, 0 );
    Action::ActionResultList results{ hit };
    auto queue = [ & ] {
      auto task = makeActionIntegrityTask( 1, target.getAsChara(), player.getAsChara(), results,
                                           Action::integrityDelayMs( true, 870 ) );
      tasks.queueTask( task );
      tasks.update( task->getQueueTimeMs() );
      return task->getQueueTimeMs();
    };
    target.setBoundEncounterId( 711 );
    auto now = queue();
    target.setBoundEncounterId( previousEncounter );
    tasks.update( now + 590 );
    if( player.getHp() != hp )
      return false;
    // Even if a wipe rebinds both actors to the original encounter before impact,
    // a queued hit from the previous attempt must be discarded.
    now = queue();
    target.setBoundEncounterId( 711 );
    target.setBoundEncounterId( previousEncounter );
    tasks.update( now + 590 );
    const auto playerEncounter = player.getBoundEncounterId();
    now = queue();
    player.setBoundEncounterId( 712 );
    player.setBoundEncounterId( playerEncounter );
    tasks.update( now + 590 );
    if( player.getHp() != hp )
      return false;
    now = queue();
    tasks.update( now + 589 );
    if( player.getHp() != hp )
      return false;
    tasks.update( now + 590 );
    if( player.getHp() + 1 != hp )
      return false;
    player.setHp( hp );
    Logger::info( "NPC impact deadline and cancelled encounter hit passed" );
  }
  {
    AI::EnemySkills first, second;
    const auto boar = []( auto& plan ) { plan.begin( 152, 16, 15, 1136178, 20 ); };
    boar( first );
    boar( second );
    if( first.ready( 100, 100, 2 ) || second.ready( 100, 100, 2 ) )
      return false;
    auto buff = first.ready( 2100, 100, 2 );
    if( !buff || buff->id != 335 || !buff->self || buff->effects.statuses.caster.size() != 1 )
      return false;
    first.recordCast( *buff, 2100 );
    if( first.ready( 2100, 100, 2 ) || second.ready( 2100, 100, 2 ) != buff ||
        first.ready( 4100, 100, 8 ) )
      return false;
    auto charge = first.ready( 4400, 100, 2 );
    if( !charge || charge->id != 334 || charge->castMs != 2500 )
      return false;
    first.recordCast( *charge, 4400 );
    if( first.ready( 9000, 100, 2 ) )
      return false;
    auto grunt = first.ready( 9250, 40, 2 );
    if( !grunt || grunt->id != 336 || grunt->effects.statuses.target.front().id != 2 )
      return false;
    first.begin( 152, 16, 15, 1136178, 19 );
    if( first.ready( 10000, 50, 1 ) || first.ready( 20000, 50, 1 ) )
      return false;
    boar( first );
    if( first.ready( 20000, 100, 2 ) || first.ready( 22000, 100, 2 ) != buff )
      return false;

    // Apply the ordinary-enemy override through the real action and integrity paths.
    AI::EnemySkills maiden;
    maiden.begin( 166, 633, 276, 4090802, 28 );
    if( maiden.ready( 100, 100, 1 ) )
      return false;
    auto mist = maiden.ready( 1100, 100, 1 );
    if( !mist || mist->id != 705 || !mist->self )
      return false;
    auto previous = target.getPos();
    target.setPos( player.getPos() + Common::Vector3{ 1.f, 0.f, 0.f }, false );
    const auto hp = player.getHp();
    TestAction cast( target.getAsChara(), mist->id, 0 );
    cast.setTargetId( target.getId() );
    if( !cast.init( 0, &mist->effects ) )
      return false;
    cast.buildActionResults();
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 301 );
    target.setPos( previous, false );
    if( !player.hasStatusEffect( 66 ) || !player.hasStatusEffectByFlag( Common::StatusEffectFlag::LockActions ) ||
        player.getHp() >= hp )
    {
      Logger::error( "Dark Mist failed: hp {} -> {}, Terror {}", hp, player.getHp(), player.hasStatusEffect( 66 ) );
      return false;
    }
    player.removeSingleStatusEffectById( 66 );
    player.setHp( hp );
    Logger::info( "Ordinary enemy skill timers, profile matching, damage and Terror passed" );
  }
  if( !testEnemyTimelines() || !testEnemyCones( player, target ) )
  {
    Logger::error( "Enemy timeline or directed cone checks failed" );
    return false;
  }
  Logger::info( "Rear Caudal Swipe and turning away from Stone Gaze passed" );
  const auto original = player.getClass();
  const auto level = player.getLevel();
  const auto changeJob = [ & ]( Common::ClassJob job ) {
    player.setClassJob( job );
    player.setLevel( level );
    player.calculateStats();
  };
  const auto use = [ & ]( uint16_t id, bool hit = true, int chance = -1 ) {
    target.resetHp();
    TestAction action( player.getAsChara(), id, 0 );
    action.setTargetId( hit ? target.getId() : Common::INVALID_GAME_OBJECT_ID );
    if( !action.init() || ( chance >= 0 && !action.setChance( static_cast< uint8_t >( chance ) ) ) )
      return false;
    action.buildActionResults();
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 301 );
    return hit == ( action.getHitChara() == target.getAsChara() );
  };

  for( const auto id : { 7, 8 } )
  {
    TestAction action( player.getAsChara(), id, 0 );
    if( !action.init() || static_cast< Common::ActionCategory >( action.getActionData()->data().Category ) != Common::ActionCategory::Autoattack )
    {
      Logger::error( "Unexpected auto-attack category for action {}", id );
      return false;
    }
  }

  changeJob( Common::ClassJob::Lancer );
  {
    Network::Packets::WorldPackets::Server::EffectPacket result( target.getId(), target.getId(), 912 );
    Common::CalcResultParam effect{};
    effect.Value = 12;
    result.addEffect( player.getId(), effect, true );
    for( uint32_t i = 0; i < 16; ++i )
    {
      result.addEffect( player.getId() + i, effect, false );
      result.addEffect( player.getId() + i, effect, false );
    }
    if( result.data().TargetCount != 16 || result.data().MainTarget != target.getId() ||
        result.data().CalcResult[ 0 ].CalcResultCt[ 0 ].Value != 12 ||
        result.data().CalcResult[ 15 ].CalcResultTg[ 1 ].Value != 12 )
      return false;
  }
  // At level 60, 565 additional parry rating gives 20 percentage points before block and crit.
  auto pDefender = Entity::make_Player();
  pDefender->setClassJob( Common::ClassJob::Lancer );
  pDefender->setLevel( 60 );
  pDefender->setStatValue( Common::BaseParam::Parry, 354 + 565 );
  pDefender->setPos( target.getPos() + Common::Vector3{ 2.f, 0.f, 0.f }, false );
  pDefender->face( target.getPos() );
  uint32_t incoming = 100;
  if( Math::CalcStats::resolvePhysicalHit( target, *pDefender, incoming, 100, 29.99f ) != Common::TypeParry ||
      incoming != 80 || Math::CalcStats::resolvePhysicalHit( target, *pDefender, incoming, 100, 30 ) == Common::TypeParry )
    return false;

  const auto sync = player.getLevelSync();
  const auto rotation = player.getRot();
  player.face( target.getPos() );
  player.setLevel( 20 );
  player.calculateStats();
  {
    TestAction surge( player.getAsChara(), 83, 0 );
    surge.setTargetId( player.getId() );
    if( !surge.init() )
      return false;
    surge.buildActionResults();
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 301 );
    if( !player.hasStatusEffect( 116 ) || !use( 7 ) || !player.hasStatusEffect( 116 ) ||
        !use( 82 ) || !player.hasStatusEffect( 116 ) )
    {
      Logger::error( "Life Surge did not survive an auto-attack and Leg Sweep" );
      return false;
    }
    auto stun = target.getStatusEffectById( 2 );
    if( !stun || stun->getDuration() != 3000 || !target.hasStatusEffectByFlag( Common::StatusEffectFlag::LockActions ) ||
        !target.hasStatusEffectByFlag( Common::StatusEffectFlag::LockControl ) )
      return false;
    target.removeSingleStatusEffectById( 2 );
    const auto before = player.getHp();
    player.setHp( 1 );
    if( !use( 75, false ) || !player.hasStatusEffect( 116 ) || !use( 75 ) ||
        player.hasStatusEffect( 116 ) || player.getHp() <= 1 ||
        player.getHp() != 1 + std::min( target.getMaxHp() - target.getHp(), player.getMaxHp() / 10 ) )
    {
      Logger::error( "Life Surge heal mismatch, HP {}, damage {}", player.getHp(), target.getMaxHp() - target.getHp() );
      return false;
    }
    player.setHp( before );
    Logger::info( "Life Surge consumption, recovery cap and Leg Sweep stun passed" );
  }
  for( const auto cap : { 13, 20 } )
  {
    player.setLevelSync( cap );
    player.calculateStats();
    TestAction flurry( player.getAsChara(), 77, 0 );
    flurry.setTargetId( player.getId() );
    if( !flurry.init() )
      return false;
    flurry.buildActionResults();
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 301 );
    auto pEffect = player.getStatusEffectById( 114 );
    uint32_t damage = 100;
    const auto parry = Math::CalcStats::resolvePhysicalHit( target, player, damage, 100, 30 );
    const auto enhanced = Math::CalcStats::resolvePhysicalHit( target, player, damage, 100, 70 );
    if( !pEffect || pEffect->getDuration() != 20000 || parry != Common::TypeParry ||
        ( enhanced == Common::TypeParry ) != ( cap == 20 ) )
    {
      Logger::error( "Keen Flurry parry failed at level sync {}", cap );
      return false;
    }
    player.removeSingleStatusEffectById( 114 );
    if( Math::CalcStats::resolvePhysicalHit( target, player, damage, 100, 30 ) == Common::TypeParry )
      return false;
  }
  player.setLevelSync( sync );
  player.setRot( rotation );
  player.setLevel( level );
  Logger::info( "Keen Flurry parry and enhanced trait level sync passed" );

  changeJob( Common::ClassJob::Gladiator );
  player.setLevel( 32 );
  const auto hp = player.getHp();
  for( const auto cap : { 31, 32 } )
  {
    player.setLevelSync( cap );
    player.calculateStats();
    TestAction buff( player.getAsChara(), Action::Convalescence, 0 );
    buff.setTargetId( player.getId() );
    if( !buff.init() )
      return false;
    buff.buildActionResults();
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 301 );

    auto pTarget = player.getAsChara();
    for( const auto id : { 120, 57 } ) // Cure and Second Wind
    {
      player.setHp( 1 );
      Action::ActionResultBuilder builder( pTarget, id, 0.f, 0, 0 );
      builder.heal( pTarget, pTarget, 100, Common::TypeRecoverHp );
      builder.sendActionResults( { pTarget } );
      const auto queued = Common::Util::getTimeMs();
      tasks.update( queued );
      tasks.update( queued + 301 );
      const auto expected = id == 57 ? 100u : cap == 32 ? 130u : 120u;
      if( player.getHp() != 1 + expected )
      {
        Logger::error( "Recovery from action {} at level {} expected {}, got {}", id, cap, expected, player.getHp() - 1 );
        return false;
      }
    }
    player.removeSingleStatusEffectById( Action::ConvalescenceStatus );
  }
  player.setLevelSync( sync );
  player.setLevel( level );
  player.setHp( hp );
  Logger::info( "Spell recovery, ability exclusion and Convalescence level sync passed" );

  changeJob( Common::ClassJob::Thaumaturge );
  player.resetHp();
  TestAction ward( player.getAsChara(), 157, 0 );
  ward.setTargetId( player.getId() );
  if( !ward.init() )
    return false;
  ward.buildActionResults();
  auto& wardTasks = Common::Service< Manager::TaskMgr >::ref();
  const auto wardTime = Common::Util::getTimeMs();
  wardTasks.update( wardTime );
  wardTasks.update( wardTime + 301 );
  const auto capacity = player.getMaxHp() * 30 / 100;
  const auto hit = [ & ]( uint32_t amount, Common::ActionType type ) {
    Action::ActionResult result( target.getAsChara(), player.getAsChara() );
    result.damage( amount, Common::TypeDamageHp, static_cast< uint8_t >( type ) );
    result.execute();
  };
  hit( 5, Common::ActionType::Slashing );
  hit( 10, Common::ActionType::Magical );
  if( !player.hasStatusEffect( 168 ) || player.getHp() != player.getMaxHp() - 5 ||
      player.getModifier( Common::ParamModifier::MagicBarrier ) != capacity - 10 )
    return false;
  hit( capacity, Common::ActionType::Magical );
  if( player.hasStatusEffect( 168 ) || player.getHp() != player.getMaxHp() - 15 )
    return false;
  player.setHp( hp );
  Logger::info( "Manaward physical bypass, absorption and overflow passed" );

  changeJob( Common::ClassJob::Conjurer );
  player.resetHp();
  const auto skinCapacity = player.getMaxHp() / 10;
  auto skin = [&] {
    TestAction cast( player.getAsChara(), 129, 0 );
    cast.setTargetId( player.getId() );
    if( !cast.init() )
      return false;
    cast.buildActionResults();
    auto start = Common::Util::getTimeMs();
    wardTasks.update( start );
    wardTasks.update( start + 301 );
    return player.getModifier( Common::ParamModifier::DamageBarrier ) == skinCapacity;
  };
  if( !skin() || skinCapacity < 3 )
    return false;
  hit( 2, Common::ActionType::Slashing );
  if( player.getHp() != player.getMaxHp() ||
      player.getModifier( Common::ParamModifier::DamageBarrier ) != skinCapacity - 2 || !skin() )
    return false;
  hit( skinCapacity + 3, Common::ActionType::Magical );
  if( player.hasStatusEffect( 151 ) || player.getHp() + 3 != player.getMaxHp() )
    return false;
  player.setHp( hp );
  Logger::info( "Stoneskin physical absorption, reapplication and magic overflow passed" );

  changeJob( Common::ClassJob::Monk );
  if( !use( 53 ) || !player.hasStatusEffect( 108 ) || !use( 54, false ) ||
      !player.hasStatusEffect( 108 ) || player.hasStatusEffect( 109 ) ||
      !use( 54 ) || player.hasStatusEffect( 108 ) || !player.hasStatusEffect( 109 ) ||
      !use( 56 ) || player.hasStatusEffect( 109 ) || !player.hasStatusEffect( 107 ) )
  {
    Logger::error( "Monk forms did not advance exclusively on a hit" );
    return false;
  }
  player.removeSingleStatusEffectById( 107 );

  changeJob( Common::ClassJob::Machinist );
  if( !use( 2866, true, 0 ) || player.hasStatusEffect( 856 ) ||
      !use( 2866, true, 100 ) || !player.hasStatusEffect( 856 ) ||
      !use( 2868, false, 100 ) || !player.hasStatusEffect( 856 ) || player.hasStatusEffect( 857 ) ||
      !use( 2868, true, 100 ) || player.hasStatusEffect( 856 ) || !player.hasStatusEffect( 857 ) ||
      !use( 2873 ) || player.hasStatusEffect( 857 ) || Action::ActionLut::getEntry( 2868 ).potency != 100 )
  {
    Logger::error( "Machinist readiness, consumption or per-cast data isolation failed" );
    return false;
  }
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
  for( const auto id : { Action::HeavyShot, Action::Maim, Action::SkullSunder, Action::StormsEye,
                         Action::StormsPath, Action::ButchersBlock } )
  {
    TestAction action( player.getAsChara(), id, 0 );
    action.setTargetId( target.getId() );
    if( !action.init() || !scripts.onStart( action ) )
    {
      Logger::error( "Missing job script for action {}", static_cast< uint16_t >( id ) );
      return false;
    }
  }

  changeJob( Common::ClassJob::Warrior );
  player.addStatusEffectById( Sapphire::StatusEffect::make_StatusEffect(
          Action::Defiance, player.getAsChara(), player.getAsChara(), 30000, 3000 ) );
  player.setLastComboActionId( 0 );
  if( !use( Action::Maim ) || player.hasStatusEffect( Action::Wrath ) )
    return false;
  TestAction maim( player.getAsChara(), Action::Maim, 0 );
  maim.init();
  player.setLastComboActionId( maim.getActionData()->data().ComboParent );
  if( !use( Action::Maim ) || !player.hasStatusEffect( Action::Wrath ) )
  {
    Logger::error( "Warrior combo did not grant Wrath through its action script" );
    return false;
  }
  player.setLastComboActionId( 0 );
  player.removeStatusEffectById( { Action::Defiance, Action::Wrath } );
  changeJob( original );

  for( const auto id : { Action::Resurrection::Raise, Action::Resurrection::Resurrect, Action::Resurrection::Ascend } )
  {
    TestAction action( player.getAsChara(), id, 0 );
    action.setTargetId( player.getId() );
    if( !action.init() || action.getActionData()->data().SelectCorpse != 1 || !scripts.onStart( action ) || action.preCheck() )
      return false;
  }
  Logger::info( "Action categories, missed attacks, forms, readiness consumption, job scripts and revival checks passed" );
  return true;
}
