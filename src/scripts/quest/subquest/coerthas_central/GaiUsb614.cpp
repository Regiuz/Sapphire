#include "quest/QuestRoute.h"

using namespace Sapphire;

// Toss Fit Workout
class GaiUsb614 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb614() : QuestRoute( 66846 )
  {
    step( 0, Trigger::Talk, 1006381, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006385, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb614 );
