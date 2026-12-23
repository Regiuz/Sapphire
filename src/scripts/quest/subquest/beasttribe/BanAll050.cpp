#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rattled in Ehcatl
class BanAll050 : public ScriptAPI::QuestRoute
{
public:
  BanAll050() : QuestRoute( 67007 )
  {
    step( 0, Trigger::Talk, 1005931, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006325, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2004257, { dialogue( 6 ) } ).interact( 45 );
    step( 3, Trigger::Talk, 1009199, { dialogue( 10 ) } );
    step( 4, Trigger::Talk, 2004261, { dialogue( 24 ) } ).interact( 3 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1009204, { prompt( 26 ), rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( BanAll050 );
