#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Matter of Tradition
class ManWil008 : public ScriptAPI::QuestRoute
{
public:
  ManWil008() : QuestRoute( 66177 )
  {
    step( 0, Trigger::Talk, 1004002, { prompt( 0 ), dialogue( 1 ) } ).travel( 131, 4107979 );
    step( 1, Trigger::Talk, 1001353, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1004093, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001353, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ManWil008 );
