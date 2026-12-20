#include "quest/QuestRoute.h"

using namespace Sapphire;

// Never Trout That I Love
class GaiUsb403 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb403() : QuestRoute( 66395 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002087, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002087 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002087 ).interact( 4 ).give( Counter::CH, 3 );
    step( 3, Trigger::Talk, 1006326, { prompt( 12 ), dialogue( 13 ) } ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 1006327, { prompt( 14 ), dialogue( 15 ) } ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 1006328, { prompt( 16 ), dialogue( 17 ) } ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006325, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb403 );
