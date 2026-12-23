#include "quest/QuestRoute.h"

using namespace Sapphire;

// This Infernal Heat
class BanAma210 : public ScriptAPI::QuestRoute
{
public:
  BanAma210() : QuestRoute( 66777 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2452 ).when( 1877 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma210 );
