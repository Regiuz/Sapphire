#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lead by Example
class ClsTan007 : public ScriptAPI::QuestRoute
{
public:
  ClsTan007() : QuestRoute( 65599 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000691, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3616, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsTan007 );
