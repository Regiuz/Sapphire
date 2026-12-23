#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Podling Peril
class BanSyl307 : public ScriptAPI::QuestRoute
{
public:
  BanSyl307() : QuestRoute( 66819 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003292 ).interact( 16 ).ambush( 1, { 4589571 } );
    step( 2, Trigger::Talk, 2003390 ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 28 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 2003292 )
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

EXPOSE_SCRIPT( BanSyl307 );
