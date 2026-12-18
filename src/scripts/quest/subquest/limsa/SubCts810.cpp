#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rising to the Challenge
class SubCts810 : public ScriptAPI::QuestRoute
{
public:
  SubCts810() : QuestRoute( 66967 )
  {
    step( 0, Trigger::Talk, 1005411, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003598, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005410, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubCts810 );
