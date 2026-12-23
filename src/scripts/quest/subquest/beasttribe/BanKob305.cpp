#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fulminating Furnaces
class BanKob305 : public ScriptAPI::QuestRoute
{
public:
  BanKob305() : QuestRoute( 66904 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 2834 ).when( 2529 ).count( Counter::AL, 1 );
    step( 3, Trigger::Talk, 2003703 ).interact( 1 ).count( Counter::AL, 2, 1 ).ambush( 9, { 4635271 } );
    step( 3, Trigger::Talk, 2003704 ).interact( 1 ).count( Counter::AL, 2, 2 ).ambush( 10, { 4635272 } );
    step( 3, Trigger::Talk, 2003705 ).interact( 1 ).count( Counter::AL, 2, 3 ).ambush( 11, { 4635273 } );
    step( 3, Trigger::Talk, 2003706 ).interact( 1 ).count( Counter::AL, 2, 4 ).ambush( 12, { 4635274 } );
    step( 3, Trigger::Talk, 2003707 ).interact( 1 ).count( Counter::AL, 2, 5 ).ambush( 13, { 4635275 } );
    step( 3, Trigger::Talk, 2003708 ).interact( 1 ).count( Counter::AL, 2, 6 ).ambush( 14, { 4635276 } );
    step( 4, Trigger::Talk, 2003703 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4635277 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003704 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4695972 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003705 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4695973 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003706 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4695974 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003707 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4695975 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003708 ).interact( 1 ).count( Counter::AH, 1, 6 ).ambush( 14, { 4695976 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005930, { prompt( 58 ), rewards( 59 ) } );
  }
};

EXPOSE_SCRIPT( BanKob305 );
