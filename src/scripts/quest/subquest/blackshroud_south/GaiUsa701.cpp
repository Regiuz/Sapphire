#include "quest/QuestRoute.h"

using namespace Sapphire;

// Helping Horn
class GaiUsa701 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa701() : QuestRoute( 66310 )
  {
    step( 0, Trigger::Talk, 1000332, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 4 ).when( 4 ).count( Counter::BH, 4 ).collect( Counter::AL ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 1000332, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 4 );
    step( 3, Trigger::Talk, 1000590, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006680, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa701 );
