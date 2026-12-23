#include "quest/QuestRoute.h"

using namespace Sapphire;

// Get a Lode of This
class BanSah203 : public ScriptAPI::QuestRoute
{
public:
  BanSah203() : QuestRoute( 66928 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003764 ).interact( 12 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4629243 } );
    step( 1, Trigger::Talk, 2003765 ).interact( 12 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4629244 } );
    step( 1, Trigger::Talk, 2003766 ).interact( 12 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4629245 } );
    step( 1, Trigger::Talk, 2003767 ).interact( 12 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4629246 } );
    step( 1, Trigger::Talk, 2003768 ).interact( 12 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4629247 } );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( BanSah203 );
