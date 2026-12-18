#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hair Club for Hyur
class GaiUsa409 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa409() : QuestRoute( 66287 )
  {
    step( 0, Trigger::Talk, 1006209, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 203 ).when( 272 ).count( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1006209, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::UseItem, 1006209, { dialogue( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa409 );
