#include "quest/QuestRoute.h"

using namespace Sapphire;

// Unfair Trading
class BanSah307 : public ScriptAPI::QuestRoute
{
public:
  BanSah307() : QuestRoute( 66942 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 1, { 4667256 } );
    step( 1, Trigger::Talk, 1005946, { dialogue( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629133, true );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 7 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 773 && enemy.getBNpcNameId() == 2539 ) ) )
      {
        if( quest.getUI8EL() < 1 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 1 )
          spawnEnemy( player, 4667256 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah307 );
