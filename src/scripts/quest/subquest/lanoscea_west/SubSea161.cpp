#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nest We Forget
class SubSea161 : public ScriptAPI::QuestRoute
{
public:
  SubSea161() : QuestRoute( 66683 )
  {
    step( 0, Trigger::Talk, 1006614, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002532 ).interact( 1 ).ambush( 1, { 4326218, 4328280 } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea161 );
