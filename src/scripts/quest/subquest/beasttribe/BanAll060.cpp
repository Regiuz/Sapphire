#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ash Not What Your Brotherhood Can Do for You
class BanAll060 : public ScriptAPI::QuestRoute
{
public:
  BanAll060() : QuestRoute( 67008 )
  {
    step( 0, Trigger::Talk, 1009204, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009230, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009159, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1005553, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( BanAll060 );
