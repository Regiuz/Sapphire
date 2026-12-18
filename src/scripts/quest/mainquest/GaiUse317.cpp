#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heretical Harassment
class GaiUse317 : public ScriptAPI::QuestRoute
{
public:
  GaiUse317() : QuestRoute( 66994 )
  {
    step( 0, Trigger::Talk, 1008969, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006530, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006384, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse317 );
