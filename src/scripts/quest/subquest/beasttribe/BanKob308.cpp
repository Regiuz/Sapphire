#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ba Go's Behest
class BanKob308 : public ScriptAPI::QuestRoute
{
public:
  BanKob308() : QuestRoute( 66907 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 0 ).count( Counter::BL, 1 ).ambush( 1, { 4620580 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Kill, 0 ).count( Counter::CH, 1 ).ambush( 2, { 4620582 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1005930, { prompt( 8 ), rewards( 9 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 2 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8BL() && ( ( enemy.getBNpcBaseId() == 2838 && enemy.getBNpcNameId() == 2522 ) ) )
      {
        if( quest.getUI8EL() < 2 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 2 )
          spawnEnemy( player, 4620580 );
        return;
      }
      if( !quest.getUI8CH() && ( ( enemy.getBNpcBaseId() == 189 && enemy.getBNpcNameId() == 1836 ) ) )
      {
        if( quest.getUI8DL() < 2 )
          quest.setUI8DL( quest.getUI8DL() + 1 );
        if( quest.getUI8DL() >= 2 )
          spawnEnemy( player, 4620582 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanKob308 );
