#include "quest/QuestRoute.h"

using namespace Sapphire;

// Growing Apart
class ClsWdk007 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk007() : QuestRoute( 66072 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000153, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1917, 1, true } }, true );
    step( 2, Trigger::Talk, 1000125, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 1917, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000153, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsWdk007 );
