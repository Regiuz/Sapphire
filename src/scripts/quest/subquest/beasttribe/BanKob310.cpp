#include "quest/QuestRoute.h"

using namespace Sapphire;

// Angry Angry Acolyte
class BanKob310 : public ScriptAPI::QuestRoute
{
public:
  BanKob310() : QuestRoute( 66909 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1008890, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 2003971 ).interact( 52 ).ambush( 1, { 4663725 } );
    step( 4, Trigger::Talk, 2003974 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635466 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003975 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4635467 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003976 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4635468 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003977 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4635469 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003978 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4635470 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1008890, { dialogue( 40 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2003979 ).interact( 52 ).ambush( 1, { 4663728 } );
    step( 7, Trigger::Talk, 2003982 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635537 } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 2003983 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4635538 } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 2003984 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4635539 } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 2003985 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4635540 } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 2003986 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4635541 } ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1005932, { prompt( 76 ), dialogue( 77 ) } );
    step( SeqFinish, Trigger::Talk, 1005930, { rewards( 84 ) } );
  }
};

EXPOSE_SCRIPT( BanKob310 );
