#include "quest/QuestRoute.h"

using namespace Sapphire;

// Grave Happenings
class GaiUsc205 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc205() : QuestRoute( 66500 )
  {
    step( 0, Trigger::Talk, 1006504, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 20 ).when( 1854 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006504, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc205 );
