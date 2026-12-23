#include "quest/QuestRoute.h"

using namespace Sapphire;

// Diplomacy of the Skillet
class ClsCul401 : public ScriptAPI::QuestRoute
{
public:
  ClsCul401() : QuestRoute( 65804 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001537, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1001537, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4712, 1, true }, { 4733, 1, true }, { 4749, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsCul401 );
