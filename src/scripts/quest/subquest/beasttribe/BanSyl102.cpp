#include "quest/QuestRoute.h"

using namespace Sapphire;

// Malodorous Mischief
class BanSyl102 : public ScriptAPI::QuestRoute
{
public:
  BanSyl102() : QuestRoute( 66794 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 140 ).when( 237 ).count( Counter::CH, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 2 );
    step( 1, Trigger::Kill, 24 ).when( 233 ).count( Counter::CL, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 2 );
    step( 1, Trigger::Kill, 178 ).when( 222 ).count( Counter::DH, 2 ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 2 );
    step( SeqFinish, Trigger::Talk, 1005561, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl102 );
