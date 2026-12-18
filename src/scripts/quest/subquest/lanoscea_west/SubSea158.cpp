#include "quest/QuestRoute.h"

using namespace Sapphire;

// Curiosity Killed the Coeurl
class SubSea158 : public ScriptAPI::QuestRoute
{
public:
  SubSea158() : QuestRoute( 66827 )
  {
    step( 0, Trigger::Talk, 1005394, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4497402, { dialogue( 2 ) } ).ambush( 1, { 4507190, 4507192 } ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1005396, { dialogue( 8 ) } ).count( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1005394, { prompt( 12 ), dialogue( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( SubSea158 );
