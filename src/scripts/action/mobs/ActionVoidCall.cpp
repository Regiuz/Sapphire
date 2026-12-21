#include <Action/Action.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Manager/TerritoryMgr.h>
#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

// Only a completed Void Call creates a Soul Collector. A stunned or dead
// follower must never leave a delayed summon behind.
class ActionVoidCall : public ScriptAPI::ActionScript
{
public:
  ActionVoidCall() : ActionScript( 1082 ) {}

  void onExecute( World::Action::Action& action ) override
  {
    auto caster = action.getSourceChara()->getAsBNpc();
    if( !caster || caster->getTerritoryTypeId() != 167 || caster->getBNpcBaseId() != 1496 ||
        !caster->isAlive() || action.isInterrupted() )
      return;
    auto zone = Common::Service< World::Manager::TerritoryMgr >::ref().getTerritoryByGuId( caster->getTerritoryId() );
    auto instance = zone ? zone->getAsInstanceContent() : nullptr;
    auto target = caster->hateListGetHighest();
    if( !instance || instance->getState() != InstanceContentState::DutyInProgress ||
        !target || !target->isAlive() || !caster->canResolveAction( *target ) )
      return;

    // Borrow an ordinary Soul Collector without moving its original spawn or
    // linking the summoned add to the pack on the upper floor.
    const auto layout = 0x80000000u | caster->getLayoutId();
    if( auto add = zone->getActiveBNpcByLayoutId( layout ); add && add->isAlive() )
      return;
    World::Encounter::EncounterBNpc summon{};
    summon.layoutId = 4248758;
    summon.type = Common::BNpcType::Enemy;
    auto add = zone->createEncounterBNpc( summon, layout, caster->getLevel(), caster->getPos() );
    if( !add )
      return;
    zone->pushActor( add );
    add->aggro( target );
  }
};

EXPOSE_SCRIPT( ActionVoidCall );
