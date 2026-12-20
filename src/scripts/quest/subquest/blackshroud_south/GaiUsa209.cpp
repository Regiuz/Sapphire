#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stash Saboteur
class GaiUsa209 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa209() : QuestRoute( 66268 )
  {
    step( 0, Trigger::Talk, 1000598, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    for( uint8_t i = 0; i < 3; ++i )
    {
      step( 1, Trigger::Talk, 2001942 + i, { dialogue( 2 + i * 2 ) } ).count( Counter::AH, 3, i + 1 ).withoutProgress();
      step( 1, Trigger::UseItem, 2001942 + i, { dialogue( 3 + i * 2 ) } )
        .count( Counter::AH, 3, i + 1 ).spend( Counter::CH );
    }
    step( SeqFinish, Trigger::Talk, 1000598, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa209 );
