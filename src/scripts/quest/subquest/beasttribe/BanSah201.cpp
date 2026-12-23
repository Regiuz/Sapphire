#include "quest/QuestRoute.h"

using namespace Sapphire;

// Move Along, Nothing to Heal Here
class BanSah201 : public ScriptAPI::QuestRoute
{
public:
  BanSah201() : QuestRoute( 66926 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 768 ).when( 2526 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSah201 );
