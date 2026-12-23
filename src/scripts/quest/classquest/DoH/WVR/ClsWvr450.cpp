#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Intervention
class ClsWvr450 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr450() : QuestRoute( 66189 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003919, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3176, 1, true }, { 3429, 1, true }, { 2829, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr450 );
