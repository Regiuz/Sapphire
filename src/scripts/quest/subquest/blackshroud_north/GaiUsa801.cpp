#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ziz Is So Ridiculous
class GaiUsa801 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa801() : QuestRoute( 66321 )
  {
    step( 0, Trigger::Talk, 1006241, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 179 ).when( 224 ).count( Counter::AL, 6 );
    step( SeqFinish, Trigger::Talk, 1006241, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa801 );
