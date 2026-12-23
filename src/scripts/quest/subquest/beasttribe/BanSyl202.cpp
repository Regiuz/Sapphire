#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Dream of Slimy
class BanSyl202 : public ScriptAPI::QuestRoute
{
public:
  BanSyl202() : QuestRoute( 66804 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 27 ).when( 164 ).count( Counter::BH, 5 ).give( Counter::BH, 5 );
    step( 1, Trigger::Kill, 763 ).when( 68 ).count( Counter::BH, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1005562, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl202 );
