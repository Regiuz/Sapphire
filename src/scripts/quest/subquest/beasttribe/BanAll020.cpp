#include "quest/QuestRoute.h"

using namespace Sapphire;

// Little Sylphs Lost
class BanAll020 : public ScriptAPI::QuestRoute
{
public:
  BanAll020() : QuestRoute( 67004 )
  {
    step( 0, Trigger::Talk, 1000193, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005565, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2004254, { dialogue( 5 ) } ).interact( 41 );
    step( SeqFinish, Trigger::Talk, 1005565, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( BanAll020 );
