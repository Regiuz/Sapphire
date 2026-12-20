#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sylphish Concerns
class GaiUsa306 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa306() : QuestRoute( 66274 )
  {
    step( 0, Trigger::Talk, 1000590, { prompt( 0 ), dialogue( 1 ) } );
    for( uint8_t i = 0; i < 5; ++i )
    {
      auto& search = step( 1, Trigger::Talk, 2001949 + i, { dialogue( 3 + 2 * i ) } )
        .interact( 12 ).count( Counter::AH, 5, i + 1 );
      if( i == 0 )
        search.ambush( 1, { 4278548 } );
      if( i == 1 )
        search.ambush( 2, { 4278551, 4278555 } );
    }
    step( SeqFinish, Trigger::Talk, 1000590, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa306 );
