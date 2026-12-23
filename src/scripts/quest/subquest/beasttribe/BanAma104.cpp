#include "quest/QuestRoute.h"

using namespace Sapphire;

// Luring Lacovie
class BanAma104 : public ScriptAPI::QuestRoute
{
public:
  BanAma104() : QuestRoute( 66761 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 1, { 4534639 } );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 4 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 358 && enemy.getBNpcNameId() == 2511 ) ) )
      {
        if( quest.getUI8EL() < 3 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 3 )
          spawnEnemy( player, 4534639 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanAma104 );
