#include "IllusionQuest.h"

using namespace Sapphire;

// Affright and Delight
class FesHlw101 : public ScriptAPI::IllusionQuest
{
public:
  FesHlw101() : IllusionQuest( 65772, 1010172, 2, { 7, 15, 13, 12 }, { 11 } )
  {
    step( 0, Trigger::Talk, 1010548, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010172, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000768, { dialogue( 4 ) } ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Talk, 1000248, { dialogue( 6 ) } ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Talk, 1000786, { dialogue( 8 ) } ).count( Counter::AH, 3, 3 );
    step( 3, Trigger::Talk, 1010172, { dialogue( 30 ) } );
    step( 4, Trigger::Talk, 1010548, { dialogue( 52 ) } );
    step( SeqFinish, Trigger::Talk, 1010549, { rewards( 54 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw101 );
