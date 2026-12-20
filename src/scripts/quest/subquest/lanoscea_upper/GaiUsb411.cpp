#include "quest/QuestRoute.h"

using namespace Sapphire;

// Red, Red Wine
class GaiUsb411 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb411() : QuestRoute( 66403 )
  {
    step( 0, Trigger::Talk, 1006333, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002096, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002096 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002260 ).interact( 4 ).give( Counter::CL, 4 );
    step( 3, Trigger::Talk, 1006334, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::AH, 4, 1 ).spend( Counter::CL );
    step( 3, Trigger::Talk, 1006335, { prompt( 8 ), dialogue( 9 ) } ).count( Counter::AH, 4, 2 ).spend( Counter::CL );
    step( 3, Trigger::Talk, 1006336, { prompt( 10 ), dialogue( 11 ) } ).count( Counter::AH, 4, 3 ).spend( Counter::CL );
    step( 3, Trigger::Talk, 1006337, { prompt( 12 ), dialogue( 13 ) } ).count( Counter::AH, 4, 4 ).spend( Counter::CL );
    step( SeqFinish, Trigger::Talk, 1006333, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb411 );
