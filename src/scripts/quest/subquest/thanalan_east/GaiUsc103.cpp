#include "quest/QuestRoute.h"

using namespace Sapphire;

// All Due Precautions
class GaiUsc103 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc103() : QuestRoute( 66490 )
  {
    step( 0, Trigger::Talk, 1006493, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006494, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006493, { prompt( 3 ), rewards( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1006494, { dialogue( 5 ) } ).withoutProgress();
  }
};

EXPOSE_SCRIPT( GaiUsc103 );
