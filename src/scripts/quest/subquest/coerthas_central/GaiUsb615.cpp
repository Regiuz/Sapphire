#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rolling with the Snowies
class GaiUsb615 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb615() : QuestRoute( 66847 )
  {
    step( 0, Trigger::Talk, 1006385, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006385, { dialogue( 2 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 2003306, { dialogue( 5 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 2003306, { dialogue( 10 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 2003306, { dialogue( 15 ) } ).withoutProgress();

    // The client has a generic Throw emote and two Snowball variants.
    for( uint32_t emote : { 85, 86, 87 } )
    {
      step( 1, Trigger::Emote, 1006385, { dialogue( 3 ) } ).when( emote );
      step( 2, Trigger::Emote, 2003306, { dialogue( 6 ) } ).when( emote );
      step( 3, Trigger::Emote, 2003306, { dialogue( 11 ) } ).when( emote );
      step( 4, Trigger::Emote, 2003306, { dialogue( 16 ) } ).when( emote );
    }
    step( SeqFinish, Trigger::Talk, 1006385, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb615 );
