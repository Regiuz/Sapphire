#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hells Have No Fury
class BanKob109 : public ScriptAPI::QuestRoute
{
public:
  BanKob109() : QuestRoute( 66869 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Emote, 1005947 ).count( Counter::AL, 5, 1 ).when( 35 );
    step( 2, Trigger::Emote, 1005948 ).count( Counter::AL, 5, 2 ).when( 35 );
    step( 2, Trigger::Emote, 1005949 ).count( Counter::AL, 5, 3 ).when( 35 );
    step( 2, Trigger::Emote, 1005950 ).count( Counter::AL, 5, 4 ).when( 35 );
    step( 2, Trigger::Emote, 1005951 ).count( Counter::AL, 5, 5 ).when( 35 );
    step( 3, Trigger::Talk, 1005932, { dialogue( 19 ) } );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 28 ) } );
  }
};

EXPOSE_SCRIPT( BanKob109 );
