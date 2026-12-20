#include "quest/QuestRoute.h"

using namespace Sapphire;

// Return to Your Dust
class GaiUsb405 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb405() : QuestRoute( 66397 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Kill, 30 ).when( 365 ).count( Counter::BH, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2002591, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002591 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2002089, { dialogue( 5 ) } ).interact( 12 ).ambush( 1, { 4294228 } ).protectedUntilItemUse();
    step( SeqFinish, Trigger::Talk, 1006325, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb405 );
