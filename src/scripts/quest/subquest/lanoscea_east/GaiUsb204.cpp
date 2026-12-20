#include "quest/QuestRoute.h"

using namespace Sapphire;

// Unrefined Methods
class GaiUsb204 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb204() : QuestRoute( 66371 )
  {
    step( 0, Trigger::Talk, 1006270, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 2002053, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002053, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 ).ambush( 1, { 4293262, 4293263 } ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002054, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002054, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 ).ambush( 3, { 4293264, 4293265 } ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002055, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002055, { dialogue( 7 ) } ).count( Counter::AH, 3, 3 ).ambush( 5, { 4293266, 4293267 } ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006270, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb204 );
