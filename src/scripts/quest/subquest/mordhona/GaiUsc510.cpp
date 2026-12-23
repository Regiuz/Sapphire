#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Organ of Choice
class GaiUsc510 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc510() : QuestRoute( 66534 )
  {
    step( 0, Trigger::Talk, 1006544, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 139 ).when( 645 ).count( Counter::AL, 5 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1006544, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc510 );
