#include "quest/QuestRoute.h"

using namespace Sapphire;

// Welcome to Morbol Country
class GaiUsx110 : public ScriptAPI::QuestRoute
{
public:
  GaiUsx110() : QuestRoute( 67097 )
  {
    step( 0, Trigger::Talk, 1006530, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 140 ).when( 237 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1006530, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsx110 );
