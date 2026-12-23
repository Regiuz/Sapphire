#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Tale of Three Cities
class GaiUsb814 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb814() : QuestRoute( 66459 )
  {
    step( 0, Trigger::Talk, 1001679, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006436, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb814 );
