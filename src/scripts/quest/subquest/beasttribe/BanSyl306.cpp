#include "quest/QuestRoute.h"

using namespace Sapphire;

// Clearing the Air
class BanSyl306 : public ScriptAPI::QuestRoute
{
public:
  BanSyl306() : QuestRoute( 66818 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Range, 4576585 ).ambush( 1, { 4551558, 4551929 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003285, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003285 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl306 );
