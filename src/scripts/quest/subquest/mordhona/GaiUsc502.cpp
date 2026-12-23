#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Sons Also Rise
class GaiUsc502 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc502() : QuestRoute( 66526 )
  {
    step( 0, Trigger::Talk, 1006677, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006545, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc502 );
