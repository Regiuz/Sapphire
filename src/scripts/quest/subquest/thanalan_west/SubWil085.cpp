#include "quest/QuestRoute.h"

using namespace Sapphire;

// Following Footfalls
class SubWil085 : public ScriptAPI::QuestRoute
{
public:
  SubWil085() : QuestRoute( 65869 )
  {
    step( 0, Trigger::Talk, 1002058, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002066, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil085 );
