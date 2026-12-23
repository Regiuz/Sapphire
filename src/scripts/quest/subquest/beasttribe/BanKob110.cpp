#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bo Zu's Blown Cover
class BanKob110 : public ScriptAPI::QuestRoute
{
public:
  BanKob110() : QuestRoute( 66870 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003950 ).interact( 52 ).ambush( 1, { 4635165 } );
    step( 3, Trigger::Talk, 2003953 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635147 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003954 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4635148 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003955 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4635149 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003956 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4635150 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003957 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4635151 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1005932, { prompt( 32 ), dialogue( 33 ) } );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 37 ) } );
  }
};

EXPOSE_SCRIPT( BanKob110 );
