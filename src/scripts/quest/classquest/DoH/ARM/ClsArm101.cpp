#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Base Fundamentals
class ClsArm101 : public ScriptAPI::QuestRoute
{
public:
  ClsArm101() : QuestRoute( 65812 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001009, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5071, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsArm101 );
