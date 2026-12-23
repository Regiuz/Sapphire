#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beauty and the Bardiche
class ClsBsm451 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm451() : QuestRoute( 65837 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001005, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001005, { prompt( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1723, 1, true }, { 1796, 1, true }, { 1659, 1, true } }, true );
    step( SeqFinish, Trigger::Talk, 1001539, { prompt( 5 ), rewards( 6 ) } ).deliver( { { 1723, 1, true }, { 1796, 1, true }, { 1659, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsBsm451 );
