#include "quest/QuestRoute.h"

using namespace Sapphire;

// Enemy at the Tidegates
class BanSah103 : public ScriptAPI::QuestRoute
{
public:
  BanSah103() : QuestRoute( 66917 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2835 ).when( 2530 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005938, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSah103 );
