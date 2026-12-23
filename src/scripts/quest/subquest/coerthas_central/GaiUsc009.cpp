#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ice Ice Daily
class GaiUsc009 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc009() : QuestRoute( 66482 )
  {
    step( 0, Trigger::Talk, 1006479, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006480, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc009 );
