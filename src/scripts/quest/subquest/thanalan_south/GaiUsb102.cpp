#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Perfect Prey
class GaiUsb102 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb102() : QuestRoute( 66357 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002044, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002044 );
    step( 2, Trigger::Talk, 2002045, { dialogue( 5 ) } ).interact( 12 ).ambush( 1, { 4293187 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1004917, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb102 );
