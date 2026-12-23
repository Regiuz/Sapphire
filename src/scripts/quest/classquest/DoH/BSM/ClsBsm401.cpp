#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forging Ahead
class ClsBsm401 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm401() : QuestRoute( 65836 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 2350, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsBsm401 );
