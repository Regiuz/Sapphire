#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dead or Sumfin' Like It
class GaiUsb404 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb404() : QuestRoute( 66396 )
  {
    step( 0, Trigger::Talk, 1006330, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 13 ).when( 398 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006330, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb404 );
