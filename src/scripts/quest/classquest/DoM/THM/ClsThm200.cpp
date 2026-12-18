#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Threat of Perplexity
class ClsThm200 : public ScriptAPI::QuestRoute
{
public:
  ClsThm200() : QuestRoute( 65887 )
  {
    step( 0, Trigger::Talk, 1001708, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001712, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002305, { dialogue( 3 ) } )
      .give( Counter::CH, 1 )
      .give( Counter::CL, 1 )
      .give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 1002322 )
      .count( Counter::AH, 3, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1002323 )
      .count( Counter::AH, 3, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1002324 )
      .count( Counter::AH, 3, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 4, Trigger::Talk, 1002305, { prompt( 16 ), dialogue( 17 ) } ).count( Counter::AH, 1 );
    step( 5, Trigger::Talk, 2001472, { dialogue( 18 ) } ).interact( 1 );
    step( 6, Trigger::Talk, 1002305, { dialogue( 21 ) } );
    step( 7, Trigger::Talk, 2001474, { prompt( 20 ) } ).interact( 1 ).challenge( 41 );
    step( 8, Trigger::Talk, 1001712, { dialogue( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 26 ) } );
    step( SeqFinish, Trigger::Talk, 1001708, { rewards( 28 ) } );
  }
};

EXPOSE_SCRIPT( ClsThm200 );
