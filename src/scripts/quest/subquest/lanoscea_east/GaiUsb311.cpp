#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bird's-eye View
class GaiUsb311 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb311() : QuestRoute( 66388 )
  {
    step( 0, Trigger::Talk, 1006273, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 1006320, { dialogue( 2 ) } ).give( Counter::CL, 4 );
    step( 2, Trigger::Talk, 2002064, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002064 ).count( Counter::AH, 4, 1 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2002065, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002065 ).count( Counter::AH, 4, 2 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2002066, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002066 ).count( Counter::AH, 4, 3 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2002677, { dialogue( 24, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002677 ).count( Counter::AH, 4, 4 ).spend( Counter::CL );
    step( 3, Trigger::Talk, 1006320, { dialogue( 16 ) } );
    step( SeqFinish, Trigger::Talk, 1006273, { rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb311 );
