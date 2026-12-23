#include "quest/QuestRoute.h"

using namespace Sapphire;

// Pickled and Brined
class GaiUsc206 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc206() : QuestRoute( 66501 )
  {
    step( 0, Trigger::Talk, 1006505, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002187, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002187, { dialogue( 3 ) } ).ambush( 1, { 4300168 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006505, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc206 );
