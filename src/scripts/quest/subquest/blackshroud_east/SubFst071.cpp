#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Hawthorne
class SubFst071 : public ScriptAPI::QuestRoute
{
public:
  SubFst071() : QuestRoute( 65757 )
  {
    step( 0, Trigger::Talk, 1000821, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1000821, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1000821, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubFst071 );
