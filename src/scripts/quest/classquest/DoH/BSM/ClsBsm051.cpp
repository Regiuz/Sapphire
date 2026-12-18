#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hammer Time
class ClsBsm051 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm051() : QuestRoute( 65829 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2341, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsBsm051 );
