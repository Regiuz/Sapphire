#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Fox in the Hen House
class ClsGld450 : public ScriptAPI::QuestRoute
{
public:
  ClsGld450() : QuestRoute( 66193 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 2872, 1, true }, { 2876, 1, true }, { 2878, 1, true } }, true );
    step( 2, Trigger::Talk, 1004097, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1004098, { prompt( 5 ), dialogue( 6 ) } ).deliver( { { 2872, 1, true }, { 2876, 1, true }, { 2878, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld450 );
