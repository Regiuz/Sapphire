#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Dangerous Delivery
class BanKob210 : public ScriptAPI::QuestRoute
{
public:
  BanKob210() : QuestRoute( 66880 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003963 ).interact( 1 ).ambush( 1, { 4635336 } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( BanKob210 );
