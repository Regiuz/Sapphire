#include "quest/QuestRoute.h"

using namespace Sapphire;

// Belles of the Ball
class BanKob207 : public ScriptAPI::QuestRoute
{
public:
  BanKob207() : QuestRoute( 66877 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } ).give( Counter::CH, 3 ).give( Counter::CL, 1 );
    step( 2, Trigger::Talk, 2003885, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003885 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 9, { 4634831 } );
    step( 2, Trigger::Talk, 2003886, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003886 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 10, { 4634832 } );
    step( 2, Trigger::Talk, 2003887, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003887 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 11, { 4634833 } );
    step( 3, Trigger::Talk, 2003888, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003888 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( 4, Trigger::Talk, 2003889 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4634838 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003890 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4634839 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003891 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4634840 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003892 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4634841 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003893 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4634842 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1005932, { prompt( 61 ), dialogue( 62 ) } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 66 ) } );
  }
};

EXPOSE_SCRIPT( BanKob207 );
