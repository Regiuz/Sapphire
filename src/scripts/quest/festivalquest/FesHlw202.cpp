#include "quest/QuestRoute.h"

using namespace Sapphire;

// Joining the Circus
class FesHlw202 : public ScriptAPI::QuestRoute
{
public:
  FesHlw202() : QuestRoute( 67686 )
  {
    step( 0, Trigger::Talk, 1015778, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1015782, { dialogue( 5 ) } );
    step( 2, Trigger::Talk, 1015783, { dialogue( 10 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1015784, { dialogue( 12 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1015785, { dialogue( 14 ) } ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Talk, 1015782, { dialogue( 18 ) } );
    step( 4, Trigger::Talk, 2006591, { dialogue( 24, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 12 ).give( Counter::BH, 3 );
    step( 5, Trigger::Talk, 1015782, { dialogue( 27 ) } ).give( Counter::BH, 3 );
    step( 6, Trigger::Talk, 1015782, { dialogue( 30 ) } ).wearAll( { 13099, 13100, 13101, 13102 }, 29 ).give( Counter::CH, 3 );
    step( 7, Trigger::Talk, 1015801, { prompt( 32 ), dialogue( 33, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).count( Counter::AL, 3, 1 ).spend( Counter::CH );
    step( 7, Trigger::Talk, 1015802, { prompt( 34 ), dialogue( 35, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).count( Counter::AL, 3, 2 ).spend( Counter::CH );
    step( 7, Trigger::Talk, 1015803, { prompt( 36 ), dialogue( 37, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).count( Counter::AL, 3, 3 ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1015782, { rewards( 40 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw202 );
