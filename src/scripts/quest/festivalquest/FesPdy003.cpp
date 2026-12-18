#include "quest/QuestRoute.h"

using namespace Sapphire;

// All the Little Ladies (Ul'dah)
class FesPdy003 : public ScriptAPI::QuestRoute
{
public:
  FesPdy003() : QuestRoute( 66840 )
  {
    step( 0, Trigger::Talk, 1005899, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy003 );
