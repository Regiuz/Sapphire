#include "quest/QuestRoute.h"

using namespace Sapphire;

// One Night in Amdapor
class SubCts003 : public ScriptAPI::QuestRoute
{
public:
  SubCts003() : QuestRoute( 66925 )
  {
    step( 0, Trigger::Talk, 1000692, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006751, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1008543, { rewards( 3 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 22 );
  }
};

EXPOSE_SCRIPT( SubCts003 );
