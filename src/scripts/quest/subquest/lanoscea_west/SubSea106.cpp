#include "quest/QuestRoute.h"

using namespace Sapphire;

// Relighting the Torch
class SubSea106 : public ScriptAPI::QuestRoute
{
public:
  SubSea106() : QuestRoute( 65939 )
  {
    step( 0, Trigger::Talk, 1003245, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003246, { dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::UseItem, 2001260, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 2001261 )
      .interact( 32 )
      .ambush( 1, { 3929855 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1003246, { prompt( 11 ), dialogue( 12 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1003245, { dialogue( 17 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1001000, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( SubSea106 );
