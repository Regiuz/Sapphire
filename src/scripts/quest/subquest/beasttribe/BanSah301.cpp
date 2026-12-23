#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tines of the Trident
class BanSah301 : public ScriptAPI::QuestRoute
{
public:
  BanSah301() : QuestRoute( 66936 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::BL, 1 ).ambush( 1, { 4635601 } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AL, 1 ).ambush( 2, { 4635602 } );
    step( 1, Trigger::Kill, 0 ).count( Counter::BH, 1 ).ambush( 3, { 4635603 } );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 9 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8BL() && ( ( enemy.getBNpcBaseId() == 765 && enemy.getBNpcNameId() == 1827 ) ) )
      {
        if( quest.getUI8EL() < 1 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 1 )
          spawnEnemy( player, 4635601 );
        return;
      }
      if( !quest.getUI8AL() && ( ( enemy.getBNpcBaseId() == 766 && enemy.getBNpcNameId() == 1828 ) ) )
      {
        if( quest.getUI8DL() < 1 )
          quest.setUI8DL( quest.getUI8DL() + 1 );
        if( quest.getUI8DL() >= 1 )
          spawnEnemy( player, 4635602 );
        return;
      }
      if( !quest.getUI8BH() && ( ( enemy.getBNpcBaseId() == 768 && enemy.getBNpcNameId() == 1830 ) ) )
      {
        if( quest.getUI8CL() < 1 )
          quest.setUI8CL( quest.getUI8CL() + 1 );
        if( quest.getUI8CL() >= 1 )
          spawnEnemy( player, 4635603 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah301 );
