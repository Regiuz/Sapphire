#include "quest/QuestRoute.h"

using namespace Sapphire;

// Reigniting the Festivities
class FesSum101 : public ScriptAPI::QuestRoute
{
public:
  FesSum101() : QuestRoute( 67660 )
  {
    step( 0, Trigger::Talk, 1015616, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1015611, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesSum101 );
