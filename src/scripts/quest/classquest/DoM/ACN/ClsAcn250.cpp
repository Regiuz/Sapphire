#include "quest/QuestRoute.h"

using namespace Sapphire;

// Grimoire Fandango
class ClsAcn250 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn250() : QuestRoute( 65996 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005227, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006195, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 2001892 )
      .interact( 3 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 4264454 } )
      .give( Counter::BH, 3 );
    step( 3, Trigger::Talk, 2001893 )
      .interact( 3 )
      .count( Counter::AH, 3, 2 )
      .ambush( 2, { 4264456 } )
      .give( Counter::BH, 3 );
    step( 3, Trigger::Talk, 2001894 )
      .interact( 3 )
      .count( Counter::AH, 3, 3 )
      .ambush( 3, { 4264457 } )
      .give( Counter::BH, 3 );
    step( 4, Trigger::Talk, 1006195, { prompt( 12 ), dialogue( 13 ) } );
    step( 5, Trigger::Emote, 2002478, { dialogue( 15 ) } ).when( 11 );
    step( 6, Trigger::Talk, 2002478, { dialogue( 23 ) } ).interact( 3 );
    step( 7, Trigger::Talk, 2002478, { dialogue( 26 ) } ).interact( 3 ).give( Counter::BH, 1 );
    step( 8, Trigger::Emote, 1005249, { dialogue( 28, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .when( 11 )
      .give( Counter::BH, 1 );
    step( 9, Trigger::Emote, 1005228, { dialogue( 31 ) } ).when( 11 ).give( Counter::BH, 1 );
    step( 10, Trigger::Talk, 1005228, { prompt( 33 ), dialogue( 34 ) } );
    step( SeqFinish, Trigger::Talk, 1000909, { rewards( 35 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn250 );
