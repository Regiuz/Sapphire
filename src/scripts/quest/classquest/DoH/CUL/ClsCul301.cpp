#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Chefsbane Cometh
class ClsCul301 : public ScriptAPI::QuestRoute
{
public:
  ClsCul301() : QuestRoute( 65802 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000956, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000973, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1000973, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 4645, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000947, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( ClsCul301 );
