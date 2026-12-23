#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sibling Rivalry
class GaiUsc807 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc807() : QuestRoute( 66567 )
  {
    step( 0, Trigger::Talk, 1006617, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 2 );
    step( 1, Trigger::Talk, 1006626, { prompt( 2 ), dialogue( 3 ) } ).count( Counter::AL, 1 ).spend( Counter::BL );
    step( 1, Trigger::Talk, 1006627, { prompt( 4 ), dialogue( 5 ) } ).count( Counter::BH, 1 ).spend( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1006617, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc807 );
