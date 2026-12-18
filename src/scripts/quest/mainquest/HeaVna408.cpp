#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Child Apart
class HeaVna408 : public ScriptAPI::QuestRoute
{
public:
  HeaVna408() : QuestRoute( 67531 )
  {
    step( 0, Trigger::Talk, 1011192, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012169, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1011192, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna408 );
