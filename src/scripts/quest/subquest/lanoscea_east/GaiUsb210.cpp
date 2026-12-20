#include "quest/QuestRoute.h"

using namespace Sapphire;

// Raptor 'round Your Little Finger
class GaiUsb210 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb210() : QuestRoute( 66377 )
  {
    step( 0, Trigger::Talk, 1006307, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2 ).when( 411 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006307, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb210 );
