#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Way the Crystals Crumble
class GaiUsc811 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc811() : QuestRoute( 66571 )
  {
    step( 0, Trigger::Talk, 1006614, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 2002455, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002455, { dialogue( 3 ) } ).ambush( 1, { 4309128, 4309129 } ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002456, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002456, { dialogue( 5 ) } ).ambush( 3, { 4309130, 4309131 } ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002457, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002457, { dialogue( 7 ) } ).ambush( 5, { 4309132, 4309133 } ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 1006614, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1007488, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc811 );
