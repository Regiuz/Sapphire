#include "quest/QuestRoute.h"

using namespace Sapphire;

// Battle of the Bottom-feeders
class BanKob104 : public ScriptAPI::QuestRoute
{
public:
  BanKob104() : QuestRoute( 66864 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 1, { 4620323 } );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 4 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 755 && enemy.getBNpcNameId() == 377 ) ) )
      {
        if( quest.getUI8EL() < 2 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 2 )
          spawnEnemy( player, 4620323 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanKob104 );
