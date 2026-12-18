#include "quest/QuestRoute.h"

using namespace Sapphire;

// Knights Be Not Proud
class HeaVna110 : public ScriptAPI::QuestRoute
{
public:
  HeaVna110() : QuestRoute( 67125 )
  {
    step( 0, Trigger::Talk, 1012348, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011231, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1012328, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna110 );
