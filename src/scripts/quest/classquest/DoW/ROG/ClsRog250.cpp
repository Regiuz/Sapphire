#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sweet Sorrows
class ClsRog250 : public ScriptAPI::QuestRoute
{
public:
  ClsRog250() : QuestRoute( 65684 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Range, 5110336 ).ambush( 1, { 5110359, 5110360, 5110361 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1010252, { prompt( 18 ), dialogue( 19 ) } );
    step( 3, Trigger::Talk, 1009943, { dialogue( 28 ) } );
    step( 4, Trigger::Talk, 1010251, { dialogue( 38 ) } );
    step( 5, Trigger::Talk, 1010251, { prompt( 40 ) } ).challenge( 94 );
    step( 6, Trigger::Talk, 1010250, { dialogue( 44 ) } );
    step( SeqFinish, Trigger::Talk, 1009943, { rewards( 47 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog250 );
