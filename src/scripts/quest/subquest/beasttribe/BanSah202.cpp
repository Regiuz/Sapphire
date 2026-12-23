#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ain't Got Time to Breed
class BanSah202 : public ScriptAPI::QuestRoute
{
public:
  BanSah202() : QuestRoute( 66927 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 1, { 4632687 } ).protectedUntilItemUse();
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 7 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 2832 && enemy.getBNpcNameId() == 2527 ) ) )
      {
        if( quest.getUI8EL() < 2 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 2 )
          spawnEnemy( player, 4632687, true );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah202 );
