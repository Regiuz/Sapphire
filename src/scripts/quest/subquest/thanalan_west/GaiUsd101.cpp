#include "quest/QuestRoute.h"

using namespace Sapphire;

// Primal Awakening
class GaiUsd101 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd101() : QuestRoute( 66695 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007685, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 2002609 ).interact( 32 );
    step( SeqFinish, Trigger::Talk, 1007627, { rewards( 6 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 30002 );
  }
};

EXPOSE_SCRIPT( GaiUsd101 );
