#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Doming Hammer
class ClsArm021 : public ScriptAPI::QuestRoute
{
public:
  ClsArm021() : QuestRoute( 65810 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001000, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5056, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsArm021 );
