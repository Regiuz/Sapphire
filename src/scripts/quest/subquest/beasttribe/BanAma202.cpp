#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thinning the Ranks
class BanAma202 : public ScriptAPI::QuestRoute
{
public:
  BanAma202() : QuestRoute( 66769 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 739 ).when( 2297 ).count( Counter::BH, 2 );
    step( 1, Trigger::Kill, 741 ).when( 249 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma202 );
