#include "quest/QuestRoute.h"

using namespace Sapphire;

// Feast of Famine
class SubSea923 : public ScriptAPI::QuestRoute
{
public:
  SubSea923() : QuestRoute( 65782 )
  {
    step( 0, Trigger::Talk, 1000856, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1000856, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 8756, 1 }, { 8775, 1 }, { 8768, 1 } } );
    step( 2, Trigger::Talk, 1000856, { prompt( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 8772, 1 }, { 8763, 1 } } );
    step( 3, Trigger::Talk, 1003585, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 1005414, { prompt( 10 ), dialogue( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 8754, 1 } } );
    step( SeqFinish, Trigger::Talk, 1000856, { rewards( 16, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubSea923 );
