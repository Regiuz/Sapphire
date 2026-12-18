#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Ill-conceived Venture
class SubCts812 : public ScriptAPI::QuestRoute
{
public:
  SubCts812() : QuestRoute( 66969 )
  {
    step( 0, Trigger::Talk, 1005412, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005413, { dialogue( 2 ), dialogue( 4 ) } ).ambush( 1, { 4696184, 4696185 } );
    step( SeqFinish, Trigger::Talk, 1003275, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( SubCts812 );
