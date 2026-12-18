#include "quest/QuestRoute.h"

using namespace Sapphire;

// Breaking Brick Mountains
class FesDxq001 : public ScriptAPI::QuestRoute
{
public:
  FesDxq001() : QuestRoute( 66824 )
  {
    step( 0, Trigger::Talk, 1005532, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005533, { dialogue( 2 ) } );

    // Only the stone or gold follow-up awards the chunk of brickman.
    for( uint32_t fate : { 661, 667, 669, 671, 673, 675, 677 } )
      step( 2, Trigger::Fate, fate ).anyTarget().give( Counter::BH, 1 );

    step( SeqFinish, Trigger::Talk, 1005533, { prompt( 3 ), rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( FesDxq001 );
