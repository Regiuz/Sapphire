#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ballista Bust-up
class BanSah204 : public ScriptAPI::QuestRoute
{
public:
  BanSah204() : QuestRoute( 66929 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2836 ).when( 2531 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSah204 );
