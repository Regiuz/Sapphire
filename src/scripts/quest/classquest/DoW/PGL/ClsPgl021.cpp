#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Hora
class ClsPgl021 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl021() : QuestRoute( 66089 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 351 ).when( 262 ).count( Counter::AL, 3 );
    step( 1, Trigger::Kill, 385 ).when( 632 ).count( Counter::BH, 3 );
    step( 1, Trigger::Kill, 205 ).when( 318 ).count( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl021 );
