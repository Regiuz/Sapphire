#include "quest/QuestRoute.h"

using namespace Sapphire;

// Plagued by Indecision
class GaiUsb504 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb504() : QuestRoute( 66409 )
  {
    step( 0, Trigger::Talk, 1006355, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 1006359, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::CL, 4 );
    step( 2, Trigger::Talk, 2002097, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002097 ).count( Counter::AH, 4, 1 ).spend( Counter::CL ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002098, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002098 ).count( Counter::AH, 4, 2 ).spend( Counter::CL ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002099, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002099 ).count( Counter::AH, 4, 3 ).spend( Counter::CL ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002100, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002100 ).count( Counter::AH, 4, 4 ).spend( Counter::CL ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006359, { dialogue( 12 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006355, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb504 );
