#include "IllusionQuest.h"

using namespace Sapphire;

// Yes We Cant
class FesHlw103 : public ScriptAPI::IllusionQuest
{
public:
  FesHlw103() : IllusionQuest( 65774, 1010174, 2, { 10, 9, 14, 12 }, { 13 } )
  {
    step( 0, Trigger::Talk, 1010550, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1010174, { dialogue( 2 ) } ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 1001310, { dialogue( 4 ), dialogue( 5 ) } ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Talk, 1001313, { dialogue( 7 ), dialogue( 8 ) } ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Talk, 1001308, { dialogue( 10 ), dialogue( 11 ) } ).count( Counter::AH, 3, 3 );
    step( 3, Trigger::Talk, 1010174, { dialogue( 25 ) } );
    step( 4, Trigger::Fate, 716 );
    step( 5, Trigger::Talk, 1010174, { dialogue( 42 ) } );
    step( 6, Trigger::Talk, 2004924, { dialogue( 46 ) } ).interact( 12 );
    step( SeqFinish, Trigger::Talk, 1010556, { rewards( 49 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw103 );
