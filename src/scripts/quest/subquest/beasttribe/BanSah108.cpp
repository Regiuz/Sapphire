#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wind from Their Sails
class BanSah108 : public ScriptAPI::QuestRoute
{
public:
  BanSah108() : QuestRoute( 66922 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 0 ).count( Counter::AH, 1 ).ambush( 1, { 4667253 } );
    step( 1, Trigger::Talk, 1005946, { dialogue( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629129, true );
    step( SeqFinish, Trigger::Talk, 1005938, { rewards( 11 ) } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 1 && !enemy.getTriggerOwnerId() )
    {
      if( !quest.getUI8AH() && ( ( enemy.getBNpcBaseId() == 765 && enemy.getBNpcNameId() == 2534 ) ||
            ( enemy.getBNpcBaseId() == 776 && enemy.getBNpcNameId() == 2535 ) ||
            ( enemy.getBNpcBaseId() == 775 && enemy.getBNpcNameId() == 2536 ) ) )
      {
        if( quest.getUI8EL() < 1 )
          quest.setUI8EL( quest.getUI8EL() + 1 );
        if( quest.getUI8EL() >= 1 )
          spawnEnemy( player, 4667253 );
        return;
      }
    }
    QuestRoute::onBNpcKill( quest, enemy, player );
  }
};

EXPOSE_SCRIPT( BanSah108 );
