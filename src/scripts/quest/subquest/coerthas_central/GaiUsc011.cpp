#include "quest/QuestRoute.h"

using namespace Sapphire;

// When a Man Loves a Woman
class GaiUsc011 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc011() : QuestRoute( 66484 )
  {
    step( 0, Trigger::Talk, 1006481, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002185, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002185, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2002616 ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006481, { prompt( 7 ), rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc011 );
