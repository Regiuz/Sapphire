#include "quest/QuestRoute.h"

using namespace Sapphire;

// One's Own Worst Critic
class ClsArm151 : public ScriptAPI::QuestRoute
{
public:
  ClsArm151() : QuestRoute( 65813 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001011, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1001001, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1001001, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 2680, 1 }, { 2231, 1 } } );
    step( 4, Trigger::Talk, 1001011, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1001000, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsArm151 );
