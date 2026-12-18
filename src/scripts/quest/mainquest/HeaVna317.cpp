#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beyond the Clouds
class HeaVna317 : public ScriptAPI::QuestRoute
{
public:
  HeaVna317() : QuestRoute( 67154 )
  {
    step( 0, Trigger::Talk, 1012661, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013195, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 2005450, { dialogue( 8 ) } ).interact( 50 ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 2005451, { dialogue( 10 ) } ).interact( 50 ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 2005452, { dialogue( 12 ) } ).interact( 50 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012664, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna317 );
