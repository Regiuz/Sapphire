#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Perilous Pumpkins
class BanSyl209 : public ScriptAPI::QuestRoute
{
public:
  BanSyl209() : QuestRoute( 66811 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003307 ).interact( 3 );
    step( 2, Trigger::Talk, 2003310 ).interact( 1 );
    step( 2, Trigger::Talk, 2003260 ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 19 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 2003307 )
      {
        applyEffect( player, 404 );
        eventMgr().eventFinish( player, getId(), 0 );
        return;
      }
      if( !player.hasStatusEffect( 404 ) )
        return;
    }
    QuestRoute::onTalk( quest, player, target );
  }

  void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
  {
    if( quest.getSeq() == 2 )
      applyEffect( player, 404 );
    if( quest.getSeq() == SeqFinish )
      player.removeSingleStatusEffectById( 404 );
  }

private:
  static void applyEffect( Entity::Player& player, uint32_t status )
  {
    if( !player.hasStatusEffect( status ) )
      player.addStatusEffect( std::make_shared< StatusEffect::StatusEffect >( status, player.getAsPlayer(),
                                                                            player.getAsPlayer(), 180000, 3000 ) );
  }
};

EXPOSE_SCRIPT( BanSyl209 );
