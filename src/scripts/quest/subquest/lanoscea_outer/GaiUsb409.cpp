#include "quest/QuestRoute.h"

using namespace Sapphire;

// Helm Me You Love Me
class GaiUsb409 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb409() : QuestRoute( 66401 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 2002093, { dialogue( 3, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002093 ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002094, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002094 ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002095, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002095 ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2002259, { dialogue( 9 ) } ).interact( 12 ).ambush( 1, { 4294858 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006325, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006324, { prompt( 12 ), rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb409 );
