#include "quest/QuestRoute.h"

using namespace Sapphire;

// Call of the Wild (Maelstrom)
class BanAll011 : public ScriptAPI::QuestRoute
{
public:
  BanAll011() : QuestRoute( 67002 )
  {
    step( 0, Trigger::Talk, 1003550, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000193, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( BanAll011 );
