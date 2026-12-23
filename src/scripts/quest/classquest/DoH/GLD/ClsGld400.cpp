#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Horns of the Green
class ClsGld400 : public ScriptAPI::QuestRoute
{
public:
  ClsGld400() : QuestRoute( 66192 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 2125, 1, true } }, true );
    step( 2, Trigger::Talk, 1004098, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 2125, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld400 );
