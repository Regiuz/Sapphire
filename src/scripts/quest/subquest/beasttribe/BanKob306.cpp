#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Meal Fit for a Fugleman
class BanKob306 : public ScriptAPI::QuestRoute
{
public:
  BanKob306() : QuestRoute( 66905 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005960, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003920 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635173 } );
    step( 2, Trigger::Talk, 2003921 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4635174 } );
    step( 2, Trigger::Talk, 2003922 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4635175 } );
    step( 2, Trigger::Talk, 2003923 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4635177 } );
    step( 2, Trigger::Talk, 2003924 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4635178 } );
    step( 3, Trigger::Talk, 2003930 ).count( Counter::AH, 1, 1 ).interact( 6 ).give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 2003931 ).count( Counter::AH, 1, 2 ).interact( 6 ).give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 2003932 ).count( Counter::AH, 1, 3 ).interact( 6 ).give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 2003933 ).count( Counter::AH, 1, 4 ).interact( 6 ).give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 2003934 ).count( Counter::AH, 1, 5 ).interact( 6 ).give( Counter::DH, 1 );
    step( 4, Trigger::Talk, 2003935 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635206 } ).give( Counter::DH, 1 );
    step( 4, Trigger::Talk, 2003936 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4635207 } ).give( Counter::DH, 1 );
    step( 4, Trigger::Talk, 2003937 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4635208 } ).give( Counter::DH, 1 );
    step( 4, Trigger::Talk, 2003938 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4635211 } ).give( Counter::DH, 1 );
    step( 4, Trigger::Talk, 2003939 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4635212 } ).give( Counter::DH, 1 );
    step( 5, Trigger::Talk, 2003945, { dialogue( 67, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003945 ).count( Counter::AH, 1, 1 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 5, Trigger::Talk, 2003946, { dialogue( 69, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003946 ).count( Counter::AH, 1, 2 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 5, Trigger::Talk, 2003947, { dialogue( 71, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003947 ).count( Counter::AH, 1, 3 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 5, Trigger::Talk, 2003948, { dialogue( 73, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003948 ).count( Counter::AH, 1, 4 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 5, Trigger::Talk, 2003949, { dialogue( 75, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003949 ).count( Counter::AH, 1, 5 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( SeqFinish, Trigger::Talk, 1005930, { prompt( 78 ), rewards( 79 ) } );
  }
};

EXPOSE_SCRIPT( BanKob306 );
