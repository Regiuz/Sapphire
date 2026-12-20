#include "quest/QuestRoute.h"

using namespace Sapphire;

// Following the Evidence
class GaiUsb802 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb802() : QuestRoute( 66447 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006412, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006413, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1006414, { dialogue( 4 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 2002139, { dialogue( 10 ) } ).count( Counter::AH, 3, 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2002141, { dialogue( 12 ) } ).count( Counter::AH, 3, 2 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2002140, { dialogue( 14 ) } ).count( Counter::AH, 3, 3 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006413, { dialogue( 19 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006414, { dialogue( 20 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 1006413, { prompt( 27 ), dialogue( 28 ) } );
    step( 4, Trigger::Talk, 1006414, { dialogue( 33 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006384, { prompt( 40 ), rewards( 41 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb802 );
