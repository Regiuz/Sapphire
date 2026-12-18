#include "quest/QuestRoute.h"

using namespace Sapphire;

// May the Best Armorer Win
class ClsArm301 : public ScriptAPI::QuestRoute
{
public:
  ClsArm301() : QuestRoute( 65816 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002107, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1001001, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1001001, { prompt( 3 ), rewards( 4 ) } ).deliver( { { 3096, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsArm301 );
