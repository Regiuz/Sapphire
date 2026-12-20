#include "quest/QuestRoute.h"

using namespace Sapphire;

// One Swallow Does Not a Victory Make
class GaiUsb402 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb402() : QuestRoute( 66394 )
  {
    step( 0, Trigger::Talk, 1006324, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006325, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb402 );
