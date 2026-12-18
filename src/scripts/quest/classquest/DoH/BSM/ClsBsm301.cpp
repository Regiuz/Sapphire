#include "quest/QuestRoute.h"

using namespace Sapphire;

// As Iron Sharpens Iron
class ClsBsm301 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm301() : QuestRoute( 65834 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001005, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000971, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1000971, { prompt( 5 ), dialogue( 6 ) } ).deliver( { { 2551, 1, true } } );
    step( 4, Trigger::Talk, 1001005, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( ClsBsm301 );
