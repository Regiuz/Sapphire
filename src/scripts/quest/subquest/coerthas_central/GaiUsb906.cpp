#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Few Good Men
class GaiUsb906 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb906() : QuestRoute( 66465 )
  {
    step( 0, Trigger::Talk, 1006453, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006454, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb906 );
