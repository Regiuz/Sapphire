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
#include "Manager/StatusEffectMgr.h"

#include <Math/CalcStats.h>
#include "Util/UtilMath.h"
#include <algorithm>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class StatusEffectFoeRequiemAura : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  StatusEffectFoeRequiemAura() : Sapphire::ScriptAPI::StatusEffectScript( FoeRequiemAura )
  {
  }

  void onApply( Entity::Chara& actor ) override
  {
    actor.removeSingleStatusEffectById( SwiftsongAura );
    actor.removeSingleStatusEffectById( ArmysPaeonAura );
    actor.removeSingleStatusEffectById( MagesBalladAura );
  }

  void onTick( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& ) override
  {
    tickSong( actor, FoeRequiemAura, statusEffectMgr() );
  }
};

EXPOSE_SCRIPT( StatusEffectFoeRequiemAura );
