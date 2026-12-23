#include "quest/QuestRoute.h"

using namespace Sapphire;

// To Catch a Cutthroat
class GaiUsc804 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc804() : QuestRoute( 66564 )
  {
    step( 0, Trigger::Talk, 1006616, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4309339, { dialogue( 2 ) } ).ambush( 1, { 4309336 } );
    step( SeqFinish, Trigger::Talk, 1006616, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc804 );
