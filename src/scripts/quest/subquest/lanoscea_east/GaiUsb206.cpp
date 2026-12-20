#include "quest/QuestRoute.h"

using namespace Sapphire;

// Pests in the Pillars
class GaiUsb206 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb206() : QuestRoute( 66373 )
  {
    step( 0, Trigger::Talk, 1006271, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 2002415, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002415, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 ).ambush( 1, { 4293271, 4293272 } ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002416, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002416, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 ).ambush( 3, { 4293273, 4293274 } ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002417, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002417, { dialogue( 7 ) } ).count( Counter::AH, 3, 3 ).ambush( 5, { 4293275 } ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006271, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb206 );
