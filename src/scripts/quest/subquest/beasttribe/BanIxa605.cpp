#include "IxalQuest.h"

using namespace Sapphire;

// Bring Your Own Ectoplasm
class BanIxa605 : public ScriptAPI::IxalQuest
{
public:
  BanIxa605() : IxalQuest( 67102 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).ambush( 1, { 4891530 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009221, { prompt( 5 ), dialogue( 6 ) } );
    delivery( SeqFinish, 1009216, { prompt( 8 ), rewards( 9 ) }, 8125 );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && enemy.getBNpcBaseId() == 45 && enemy.getBNpcNameId() == 2918 &&
        !enemy.getTriggerOwnerId() )
    {
      spawnEnemy( player, 4891530, false );
      return;
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanIxa605 );
