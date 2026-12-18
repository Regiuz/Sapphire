#include "IllusionQuest.h"

using namespace Sapphire;

// A Plague of Pumpkins
class FesHlw102 : public ScriptAPI::IllusionQuest
{
public:
  FesHlw102() : IllusionQuest( 65773, 1010173, 4, { 8, 16, 13, 12 }, { 7, 20, 40 } )
  {
    step( 0, Trigger::Talk, 1010549, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1010173, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2004871, { dialogue( 4 ), dialogue( 5 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2004872, { dialogue( 17 ), dialogue( 18 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2004873, { dialogue( 37 ), dialogue( 38 ) } ).interact( 1 );
    step( 5, Trigger::Talk, 1010173, { dialogue( 62 ) } );
    step( 6, Trigger::Talk, 1010549, { dialogue( 71 ) } );
    step( SeqFinish, Trigger::Talk, 1010550, { rewards( 73 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw102 );
