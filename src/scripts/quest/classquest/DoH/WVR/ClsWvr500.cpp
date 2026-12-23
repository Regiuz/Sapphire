#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Miner Reborn
class ClsWvr500 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr500() : QuestRoute( 66190 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ), dialogue( 50, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1003818, { prompt( 1 ), dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3215, 1, true }, { 3475, 1, true }, { 2895, 1, true } } );
    step( 2, Trigger::Talk, 1003921, { dialogue( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( ClsWvr500 );
