#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sirius Business
class SubCts001 : public ScriptAPI::QuestRoute
{
public:
  SubCts001() : QuestRoute( 66744 )
  {
    step( 0, Trigger::Talk, 1005525, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005398, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1006503, { rewards( 3 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 17 );
  }
};

EXPOSE_SCRIPT( SubCts001 );
