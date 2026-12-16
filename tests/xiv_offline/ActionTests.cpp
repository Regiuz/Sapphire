#include "TestSuites.h"

#include <Logging/Logger.h>
#include <Service.h>
#include <Util/Util.h>
#include "Action/Action.h"
#include "Action/CommonAction.h"
#include "Script/ScriptMgr.h"
#include "StatusEffect/StatusEffect.h"
#include "Action/Resurrection.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "Manager/TaskMgr.h"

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
}// namespace

bool Tests::testActionRules( Entity::Player& player, Entity::BNpc& target )
{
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
