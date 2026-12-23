#include "quest/QuestRoute.h"

using namespace Sapphire;

// Revenge of the Chefsbane
class ClsCul501 : public ScriptAPI::QuestRoute
{
public:
  ClsCul501() : QuestRoute( 65806 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000956, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001537, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1002079, { dialogue( 4 ) } ).count( Counter::AL, 1 );
    step( 3, Trigger::Talk, 1000962, { dialogue( 5 ) } ).count( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1003277, { dialogue( 6 ) } ).count( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1000899, { dialogue( 7 ) } ).count( Counter::CH, 1 );
    step( 4, Trigger::Talk, 1001537, { dialogue( 8 ) } );
    step( 5, Trigger::Talk, 1001029, { prompt( 9 ), dialogue( 10 ), dialogue( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4647, 1, true }, { 4678, 1, true }, { 4715, 1, true }, { 4713, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000947, { rewards( 12, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ClsCul501 );
