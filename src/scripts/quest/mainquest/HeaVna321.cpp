#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mogwin's Trial
class HeaVna321 : public ScriptAPI::QuestRoute
{
public:
  HeaVna321() : QuestRoute( 67158 )
  {
    step( 0, Trigger::Talk, 1012083, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1015174, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1012079, { dialogue( 4 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1012081, { dialogue( 6 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1012083, { dialogue( 8 ) } );
    step( 3, Trigger::Talk, 2005456 ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1012083, { prompt( 17 ), rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna321 );
