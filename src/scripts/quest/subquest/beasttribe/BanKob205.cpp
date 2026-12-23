#include "quest/QuestRoute.h"

using namespace Sapphire;

// Operation Riffraff
class BanKob205 : public ScriptAPI::QuestRoute
{
public:
  BanKob205() : QuestRoute( 66875 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005960, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003743 ).interact( 51 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003744, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003744 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( 4, Trigger::Talk, 2003745 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4627502 } );
    step( 4, Trigger::Talk, 2003746 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4627503 } );
    step( 4, Trigger::Talk, 2003747 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4627504 } );
    step( 4, Trigger::Talk, 2003748 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4627505 } );
    step( 4, Trigger::Talk, 2003749 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4627506 } );
    step( 4, Trigger::Talk, 2003750 ).interact( 1 ).count( Counter::AH, 1, 6 ).ambush( 14, { 4627507 } );
    step( 4, Trigger::Talk, 2003751 ).interact( 1 ).count( Counter::AH, 1, 7 ).ambush( 15, { 4627508 } );
    step( 5, Trigger::Talk, 2003745 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4627509 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003746 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4696007 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003747 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4696008 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003748 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4696009 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003749 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4696010 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003750 ).interact( 1 ).count( Counter::AH, 1, 6 ).ambush( 14, { 4696011 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003751 ).interact( 1 ).count( Counter::AH, 1, 7 ).ambush( 15, { 4696012 } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1005932, { prompt( 62 ), dialogue( 63 ) } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 67 ) } );
  }
};

EXPOSE_SCRIPT( BanKob205 );
