#include "quest/QuestRoute.h"

using namespace Sapphire;

// Another Turn in the Coil
class GaiUsd301 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd301() : QuestRoute( 66849 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ), dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1008538, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1008539, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1008538, { rewards( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 30007 );
  }
};

EXPOSE_SCRIPT( GaiUsd301 );
