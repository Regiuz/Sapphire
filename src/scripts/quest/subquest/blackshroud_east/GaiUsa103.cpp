#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dance Dance Diplomacy
class GaiUsa103 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa103() : QuestRoute( 66253 )
  {
    step( 0, Trigger::Talk, 1006674, { prompt( 0 ) } );
    constexpr uint32_t sylphs[] = { 1000563, 1000437, 1000576, 1000585, 1000584, 1000587, 1000578, 1000277 };
    for( uint8_t i = 0; i < 8; ++i )
    {
      step( 1, Trigger::Talk, sylphs[ i ], { dialogue( 1 + 3 * i ) } ).withoutProgress();
      step( 1, Trigger::Emote, sylphs[ i ], { dialogue( 2 + 3 * i ) } )
        .when( 11 ).count( Counter::AH, 8, i + 1 );
      step( 1, Trigger::Emote, sylphs[ i ], { dialogue( 3 + 3 * i ) } ).count( Counter::AH, 8, i + 1 ).withoutProgress();
    }
    step( SeqFinish, Trigger::Talk, 1006674, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa103 );
