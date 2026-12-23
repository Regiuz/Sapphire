#include "quest/QuestRoute.h"

using namespace Sapphire;

// Death Becomes You
class GaiUsb613 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb613() : QuestRoute( 66431 )
  {
    step( 0, Trigger::Talk, 1006386, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006392, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb613 );
