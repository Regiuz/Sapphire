#include "quest/QuestRoute.h"

using namespace Sapphire;

// Topaz Teachings
class ClsAcn149 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn149() : QuestRoute( 66639 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005199, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1000909, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn149 );
