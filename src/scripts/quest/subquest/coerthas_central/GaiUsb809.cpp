#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where's My Juice
class GaiUsb809 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb809() : QuestRoute( 66454 )
  {
    step( 0, Trigger::Talk, 1006436, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Emote, 1001679, { rewards( 3 ) } ).when( 12 );
  }
};

EXPOSE_SCRIPT( GaiUsb809 );
