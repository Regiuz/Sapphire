#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Cross-pein Hammer
class ClsBsm021 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm021() : QuestRoute( 65828 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5056, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsBsm021 );
