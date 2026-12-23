#include "BardSong.h"
#include <Action/Action.h>
#include <Action/CommonAction.h>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <StatusEffect/StatusEffect.h>

#include <Network/Util/PacketUtil.h>

#include "Manager/PartyMgr.h"

#include <Math/CalcStats.h>
#include "Util/UtilMath.h"
#include <algorithm>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class StatusEffectArmysPaeonAura : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  StatusEffectArmysPaeonAura() : Sapphire::ScriptAPI::StatusEffectScript( ArmysPaeonAura )
  {
  }

  void onApply( Entity::Chara& actor ) override
  {
    actor.removeSingleStatusEffectById( SwiftsongAura );
    actor.removeSingleStatusEffectById( ArmysPaeonStatus );
    actor.removeSingleStatusEffectById( MagesBalladAura );
    actor.removeSingleStatusEffectById( FoeRequiemAura );
  }

  void onTick( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& ) override
  {
    tickSong( actor, ArmysPaeonAura, statusEffectMgr() );
  }
};

EXPOSE_SCRIPT( StatusEffectArmysPaeonAura );
