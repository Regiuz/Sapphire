#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where There Is Smoke
class GaiUsa504 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa504() : QuestRoute( 66292 )
  {
    step( 0, Trigger::Talk, 1006196, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001965, { dialogue( 2 ) } ).interact( 1 ).withoutProgress();
    step( 1, Trigger::UseItem, 2001965, { dialogue( 3 ) } ).ambush( 1, { 4279981 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006196, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa504 );
