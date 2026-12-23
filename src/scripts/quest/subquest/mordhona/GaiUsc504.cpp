#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hit the Hippogryphs
class GaiUsc504 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc504() : QuestRoute( 66528 )
  {
    step( 0, Trigger::Talk, 1006725, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 645 ).when( 789 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1006725, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc504 );
