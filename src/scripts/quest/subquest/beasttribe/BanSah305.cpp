#include "quest/QuestRoute.h"

using namespace Sapphire;

// Reaving in a Hurry
class BanSah305 : public ScriptAPI::QuestRoute
{
public:
  BanSah305() : QuestRoute( 66940 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::BL, 1 ).ambush( 1, { 4631464 } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 2, { 4631468 } );
    step( 1, Trigger::Kill, 0 ).count( Counter::BH, 1 ).ambush( 3, { 4631469 } );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 9 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8BL() && ( ( enemy.getBNpcBaseId() == 773 && enemy.getBNpcNameId() == 347 ) ) )
      {
        if( quest.getUI8EL() < 1 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 1 )
          spawnEnemy( player, 4631464 );
        return;
      }
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 776 && enemy.getBNpcNameId() == 559 ) ) )
      {
        if( quest.getUI8DL() < 1 )
          quest.setUI8DL( quest.getUI8DL() + 1 );
        if( quest.getUI8DL() >= 1 )
          spawnEnemy( player, 4631468 );
        return;
      }
      if( !quest.getUI8BH() && ( ( enemy.getBNpcBaseId() == 774 && enemy.getBNpcNameId() == 345 ) ) )
      {
        if( quest.getUI8CL() < 1 )
          quest.setUI8CL( quest.getUI8CL() + 1 );
        if( quest.getUI8CL() >= 1 )
          spawnEnemy( player, 4631469 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah305 );
