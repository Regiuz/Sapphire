#include "quest/QuestRoute.h"

using namespace Sapphire;

// Digging for Answers
class BanAll040 : public ScriptAPI::QuestRoute
{
public:
  BanAll040() : QuestRoute( 67006 )
  {
    step( 0, Trigger::Talk, 1005937, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004280, { dialogue( 7 ), dialogue( 8 ) } ).interact( 3 );
    step( 2, Trigger::Talk, 1000972, { dialogue( 16 ) } );
    step( 3, Trigger::Talk, 1003550, { dialogue( 23 ) } );
    step( 4, Trigger::Talk, 1005931, { dialogue( 25 ) } );
    step( 5, Trigger::Talk, 1009155, { dialogue( 27 ) } ).count( Counter::AL, 3, 1 );
    step( 5, Trigger::Talk, 1009156, { dialogue( 29 ) } ).count( Counter::AL, 3, 2 );
    step( 5, Trigger::Talk, 1009157, { dialogue( 31 ) } ).count( Counter::AL, 3, 3 );
    step( 6, Trigger::Talk, 1009299, { dialogue( 36 ) } ).interact( 35 );
    step( SeqFinish, Trigger::Talk, 1005931, { rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( BanAll040 );
