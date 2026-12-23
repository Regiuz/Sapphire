#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bane of the Barbs
class BanSyl310 : public ScriptAPI::QuestRoute
{
public:
  BanSyl310() : QuestRoute( 66822 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2465 ).when( 2316 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl310 );
