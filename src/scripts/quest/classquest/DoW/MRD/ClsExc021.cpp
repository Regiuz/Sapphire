#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Axe
class ClsExc021 : public ScriptAPI::QuestRoute
{
public:
  ClsExc021() : QuestRoute( 65848 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 347 ).count( Counter::AL, 3 );
    step( 1, Trigger::Kill, 338 ).count( Counter::BH, 3 );
    step( 1, Trigger::Kill, 49 ).count( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc021 );
