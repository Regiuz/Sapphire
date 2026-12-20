#include "quest/QuestRoute.h"

using namespace Sapphire;

// It's Probably Not Pirates
class GaiUsc201 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc201() : QuestRoute( 66496 )
  {
    step( 0, Trigger::Talk, 1006497, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006498, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1006499, { dialogue( 3 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1006500, { dialogue( 4 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006497, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc201 );
