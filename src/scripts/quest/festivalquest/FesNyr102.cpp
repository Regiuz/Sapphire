#include "quest/QuestRoute.h"

using namespace Sapphire;

// All's Wool That Ends Wool
class FesNyr102 : public ScriptAPI::QuestRoute
{
public:
  FesNyr102() : QuestRoute( 65823 )
  {
    step( 0, Trigger::Talk, 1010715, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010715, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000938, { prompt( 3 ), dialogue( 4 ) } )
      .count( Counter::BH, 2, 1 )
      .deliver( { { 9269, 1 }, { 9270, 1 }, { 9271, 1 } } );
    step( 2, Trigger::Talk, 1010714, { dialogue( 6 ) } ).count( Counter::BH, 2, 2 );
    step( 2, Trigger::Talk, 1001217, { dialogue( 8 ) } ).count( Counter::AL, 1, 3 );
    step( 3, Trigger::Talk, 1010715, { dialogue( 12 ) } );
    step( 4, Trigger::Emote, 1010727, { dialogue( 16 ) } ).when( 6 );
    step( 5, Trigger::Say, 1010727, { dialogue( 21 ) } );
    step( SeqFinish, Trigger::Emote, 1010727, { rewards( 26 ) } ).when( 58 );
  }
};

EXPOSE_SCRIPT( FesNyr102 );
