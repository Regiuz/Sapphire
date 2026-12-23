#include "quest/QuestRoute.h"

using namespace Sapphire;

// Can't Do It without U
class GaiUsc704 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc704() : QuestRoute( 66552 )
  {
    step( 0, Trigger::Talk, 1007483, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004917, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc704 );
