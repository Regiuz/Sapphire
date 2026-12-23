#include "quest/QuestRoute.h"

using namespace Sapphire;

// Raising a Stink
class BanSyl110 : public ScriptAPI::QuestRoute
{
public:
  BanSyl110() : QuestRoute( 66802 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2660 ).when( 2314 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl110 );
