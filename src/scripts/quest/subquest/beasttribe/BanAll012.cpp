#include "quest/QuestRoute.h"

using namespace Sapphire;

// Call of the Wild (Immortal Flames)
class BanAll012 : public ScriptAPI::QuestRoute
{
public:
  BanAll012() : QuestRoute( 67003 )
  {
    step( 0, Trigger::Talk, 1001634, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000193, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( BanAll012 );
