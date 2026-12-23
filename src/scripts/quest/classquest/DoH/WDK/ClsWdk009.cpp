#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gone till the Sixth Astral Moon
class ClsWdk009 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk009() : QuestRoute( 66074 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000162, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000125, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1000153, { prompt( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1937, 1, true }, { 1862, 1, true }, { 2039, 1, true } }, true );
    step( 4, Trigger::Talk, 1000125, { prompt( 7 ), dialogue( 8 ) } ).deliver( { { 1937, 1, true }, { 1862, 1, true }, { 2039, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000153, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( ClsWdk009 );
