#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Sins of Antiquity
class HeaVna405 : public ScriptAPI::QuestRoute
{
public:
  HeaVna405() : QuestRoute( 67177 )
  {
    step( 0, Trigger::Talk, 1013227, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1011223, { prompt( 9 ) } ).travel( 428, 5821838, true );
    step( SeqFinish, Trigger::Talk, 1013183, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna405 );
