#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lominsan Rubbish
class SubWil093 : public ScriptAPI::QuestRoute
{
public:
  SubWil093() : QuestRoute( 65878 )
  {
    step( 0, Trigger::Talk, 1002069, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001382 ).interact( 15 ).count( Counter::AL, 8, 1 );
    step( 1, Trigger::Talk, 2001383 ).interact( 15 ).count( Counter::AL, 8, 2 );
    step( 1, Trigger::Talk, 2001384 ).interact( 15 ).count( Counter::AL, 8, 3 );
    step( 1, Trigger::Talk, 2001475 ).interact( 15 ).count( Counter::AL, 8, 4 );
    step( 1, Trigger::Talk, 2001476 ).interact( 15 ).count( Counter::AL, 8, 5 );
    step( 1, Trigger::Talk, 2001477 ).interact( 15 ).count( Counter::AL, 8, 6 );
    step( 1, Trigger::Talk, 2001478 ).interact( 15 ).count( Counter::AL, 8, 7 );
    step( 1, Trigger::Talk, 2001479 ).interact( 15 ).count( Counter::AL, 8, 8 );
    step( SeqFinish, Trigger::Talk, 1002069, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( SubWil093 );
