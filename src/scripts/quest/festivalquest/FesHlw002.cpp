#include "quest/QuestRoute.h"

using namespace Sapphire;

// Show Me the Candy
class FesHlw002 : public ScriptAPI::QuestRoute
{
public:
  FesHlw002() : QuestRoute( 66700 )
  {
    step( 0, Trigger::Talk, 1005480, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005480, { dialogue( 3 ) } ).wear( 6108, 4 );
    step( 2, Trigger::Talk, 1005479, { dialogue( 6 ) } ).wear( 6108, 7 );
    step( 3, Trigger::Emote, 1005482, { dialogue( 9 ) } ).when( 7 ).wear( 6108, 11 ).give( Counter::BH, 1 );
    step( 4, Trigger::Emote, 1005482, { dialogue( 14 ) } ).when( 29 ).wear( 6108, 16 ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1005489, { dialogue( 19 ) } ).wear( 6108, 20 ).interact( 48 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2002758 ).count( Counter::AL, 4, 1 ).interact( 15 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 4 );
    step( 6, Trigger::Talk, 2002759 ).count( Counter::AL, 4, 2 ).interact( 15 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 4 );
    step( 6, Trigger::Talk, 2002760 ).count( Counter::AL, 4, 3 ).interact( 15 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 4 );
    step( 6, Trigger::Talk, 2002761 ).count( Counter::AL, 4, 4 ).interact( 15 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 4 );
    step( 7, Trigger::Talk, 1005489, { prompt( 29 ), dialogue( 30 ) } ).wear( 6108, 31 ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 8, Trigger::Talk, 1005474, { dialogue( 33 ) } ).wear( 6108, 34 ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 9, Trigger::Talk, 1005483, { prompt( 35 ), dialogue( 36 ) } ).wear( 6108, 37 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 10, Trigger::Talk, 1005483, { prompt( 38 ), dialogue( 39 ) } ).wear( 6108, 40 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005483, { prompt( 41 ), rewards( 42 ) } ).wear( 6108, 43 );
  }
};

EXPOSE_SCRIPT( FesHlw002 );
