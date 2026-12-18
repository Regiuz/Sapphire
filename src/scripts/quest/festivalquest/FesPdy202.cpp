#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sugar, Spice, and Everything Rice
class FesPdy202 : public ScriptAPI::QuestRoute
{
public:
  FesPdy202() : QuestRoute( 67758 )
  {
    step( 0, Trigger::Talk, 1016361, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016404, { prompt( 2 ), dialogue( 3 ) } ).count( Counter::AH, 2, 1 );
    step( 1, Trigger::Talk, 1016405, { prompt( 5 ), dialogue( 6 ) } ).count( Counter::AH, 2, 2 );
    step( 1, Trigger::Talk, 1016406, { prompt( 8 ), dialogue( 9 ) } ).count( Counter::AH, 2, 3 );
    step( 1, Trigger::Talk, 1016407, { prompt( 11 ), dialogue( 12 ) } ).count( Counter::AH, 2, 4 );
    step( 1, Trigger::Talk, 1016408, { prompt( 14 ), dialogue( 15 ) } ).count( Counter::AH, 2, 5 );
    step( 1, Trigger::Talk, 1016409, { prompt( 17 ), dialogue( 18 ) } ).count( Counter::AH, 2, 6 );
    step( 1, Trigger::Talk, 1016410, { prompt( 20 ), dialogue( 21 ) } ).count( Counter::AH, 2, 7 );
    step( 1, Trigger::Talk, 1016411, { dialogue( 23 ), prompt( 24 ) } ).count( Counter::AH, 2, 8 );
    step( SeqFinish, Trigger::Talk, 1016361, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy202 );
