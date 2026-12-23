#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ripe for the Picking
class BanSyl301 : public ScriptAPI::QuestRoute
{
public:
  BanSyl301() : QuestRoute( 66813 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 23 ).when( 162 ).count( Counter::BH, 6 ).give( Counter::BH, 6 );
    step( 1, Trigger::Kill, 33 ).when( 165 ).count( Counter::BH, 6 ).give( Counter::BH, 6 );
    step( SeqFinish, Trigger::Talk, 1005563, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl301 );
