#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tataru's Surprise
class HeaVna604 : public ScriptAPI::QuestRoute
{
public:
  HeaVna604() : QuestRoute( 67189 )
  {
    step( 0, Trigger::Talk, 1012398, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000691, { dialogue( 4 ) } ).count( Counter::AL, 2, 1 );
    step( 1, Trigger::Talk, 1000692, { dialogue( 9 ) } ).count( Counter::AL, 2, 2 );
    step( SeqFinish, Trigger::Talk, 1012398, { prompt( 11 ), rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna604 );
