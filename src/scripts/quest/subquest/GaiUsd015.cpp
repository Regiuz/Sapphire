#include "quest/QuestRoute.h"

using namespace Sapphire;

// To Tussle with Gods
class GaiUsd015 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd015() : QuestRoute( 66734 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1001304, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1006951, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd015 );
