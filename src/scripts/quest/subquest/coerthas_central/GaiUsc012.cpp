#include "quest/QuestRoute.h"

using namespace Sapphire;

// Whey Too into You
class GaiUsc012 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc012() : QuestRoute( 66485 )
  {
    step( 0, Trigger::Talk, 1006480, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006482, { dialogue( 4 ) } ).interact( 35 ).ambush( 1, { 4299028 } ).guardedBy( 4298945 );
    step( SeqFinish, Trigger::Talk, 1006480, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc012 );
