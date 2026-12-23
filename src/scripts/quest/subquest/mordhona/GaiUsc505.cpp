#include "quest/QuestRoute.h"

using namespace Sapphire;

// Straight Outta Abalathia
class GaiUsc505 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc505() : QuestRoute( 66529 )
  {
    step( 0, Trigger::Talk, 1006549, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007637, { dialogue( 2 ) } ).ambush( 1, { 4297317 } );
    step( SeqFinish, Trigger::Talk, 1006549, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc505 );
