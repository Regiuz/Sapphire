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

class StatusEffectMagesBalladAura : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  StatusEffectMagesBalladAura() : Sapphire::ScriptAPI::StatusEffectScript( MagesBalladAura )
  {
  }

  void onApply( Entity::Chara& actor ) override
  {
    actor.removeSingleStatusEffectById( SwiftsongAura );
    actor.removeSingleStatusEffectById( MagesBalladStatus );
    actor.removeSingleStatusEffectById( ArmysPaeonAura );
    actor.removeSingleStatusEffectById( FoeRequiemAura );
  }

  void onTick( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& ) override
  {
    tickSong( actor, MagesBalladAura, statusEffectMgr() );
  }
};

EXPOSE_SCRIPT( StatusEffectMagesBalladAura );
