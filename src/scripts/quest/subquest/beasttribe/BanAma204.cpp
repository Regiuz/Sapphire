#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beacon Keepers
class BanAma204 : public ScriptAPI::QuestRoute
{
public:
  BanAma204() : QuestRoute( 66771 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 4 );
    step( 1, Trigger::Talk, 2003323, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003323 ).count( Counter::AH, 4, 1 ).spend( Counter::EH ).ambush( 9, { 4545525 } );
    step( 1, Trigger::Talk, 2003324, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003324 ).count( Counter::AH, 4, 2 ).spend( Counter::EH ).ambush( 10, { 4545528 } );
    step( 1, Trigger::Talk, 2003325, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003325 ).count( Counter::AH, 4, 3 ).spend( Counter::EH ).ambush( 11, { 4545529 } );
    step( 1, Trigger::Talk, 2003326, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003326 ).count( Counter::AH, 4, 4 ).spend( Counter::EH ).ambush( 12, { 4545531 } );
    step( 1, Trigger::Talk, 2003327, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003327 ).count( Counter::AH, 4, 5 ).spend( Counter::EH ).ambush( 13, { 4545532 } );
    step( 1, Trigger::Talk, 2003328, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003328 ).count( Counter::AH, 4, 6 ).spend( Counter::EH ).ambush( 14, { 4545533 } );
    step( 1, Trigger::Talk, 2003329, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003329 ).count( Counter::AH, 4, 7 ).spend( Counter::EH ).ambush( 15, { 4545537 } );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanAma204 );
