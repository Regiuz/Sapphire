#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Puissance of Love
class FesVlt001 : public ScriptAPI::QuestRoute
{
public:
  FesVlt001() : QuestRoute( 66833 )
  {
    step( 0, Trigger::Talk, 1005592, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005591, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt001 );
