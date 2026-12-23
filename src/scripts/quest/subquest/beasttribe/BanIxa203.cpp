#include "IxalQuest.h"

using namespace Sapphire;

// What Evil Lurks in the Hearts of Golems
class BanIxa203 : public ScriptAPI::IxalQuest
{
public:
  BanIxa203() : IxalQuest( 67042 )
  {
    step( 0, Trigger::Talk, 1009212, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Kill, 0 ).ambush( 1, { 4890865 } ).protectedUntilItemUse( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 7 ), dialogue( 8 ) } );
    delivery( SeqFinish, 1009212, { prompt( 10 ), rewards( 11 ) }, 8097 );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && enemy.getBNpcBaseId() == 30 && enemy.getBNpcNameId() == 30 &&
        !enemy.getTriggerOwnerId() )
    {
      spawnEnemy( player, 4890865, true );
      return;
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanIxa203 );
