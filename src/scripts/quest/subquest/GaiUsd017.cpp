#include "quest/QuestRoute.h"

using namespace Sapphire;

// The King Lives
class GaiUsd017 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd017() : QuestRoute( 66948 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000168, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1008544, { rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20012 );
  }
};

EXPOSE_SCRIPT( GaiUsd017 );
