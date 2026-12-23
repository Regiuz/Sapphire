#include "quest/QuestRoute.h"

using namespace Sapphire;

// Call of the Wild (Twin Adder)
class BanAll010 : public ScriptAPI::QuestRoute
{
public:
  BanAll010() : QuestRoute( 67001 )
  {
    step( 0, Trigger::Talk, 1009294, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000193, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( BanAll010 );
