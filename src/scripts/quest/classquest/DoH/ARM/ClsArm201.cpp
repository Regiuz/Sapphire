#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Armorer's Pride
class ClsArm201 : public ScriptAPI::QuestRoute
{
public:
  ClsArm201() : QuestRoute( 65814 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001001, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2236, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsArm201 );
