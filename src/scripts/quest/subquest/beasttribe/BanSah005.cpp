#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Clutchfather, Like Son
class BanSah005 : public ScriptAPI::QuestRoute
{
public:
  BanSah005() : QuestRoute( 66914 )
  {
    step( 0, Trigger::Talk, 1005937, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006614, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005937, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 2004024 ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1005937, { prompt( 15 ), dialogue( 16 ) } );
    step( 5, Trigger::Talk, 1005946, { dialogue( 19 ), dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629127 );
    step( 6, Trigger::Kill, 0 ).count( Counter::AH, 1 ).ambush( 1, { 4667376 } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1008922, { dialogue( 30, NONE ) } ).withoutProgress();
    step( 7, Trigger::UseItem, 1008922, { dialogue( 32, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1008923, { dialogue( 36, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 9, Trigger::Talk, 1005937, { prompt( 39 ), dialogue( 40, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1005946, { dialogue( 26 ), dialogue( 27, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629127, true );
    step( 7, Trigger::Talk, 1005946, { dialogue( 26 ), dialogue( 27, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629127, true );
    step( SeqFinish, Trigger::Talk, 1003281, { rewards( 42 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 6 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AH() && ( ( enemy.getBNpcBaseId() == 775 && enemy.getBNpcNameId() == 2542 ) ||
            ( enemy.getBNpcBaseId() == 765 && enemy.getBNpcNameId() == 2543 ) ) )
      {
        if( quest.getUI8EL() < 1 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 1 )
          spawnEnemy( player, 4667376 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah005 );
