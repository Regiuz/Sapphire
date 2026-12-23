#include "quest/QuestRoute.h"

using namespace Sapphire;

// Into the Valley of the Skull
class GaiUsc801 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc801() : QuestRoute( 66561 )
  {
    step( 0, Trigger::Talk, 1007488, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc801 );
