#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moxia's Magnum Opus
class BanSyl309 : public ScriptAPI::QuestRoute
{
public:
  BanSyl309() : QuestRoute( 66821 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 3 );
    step( 1, Trigger::Talk, 2003294, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003294 ).count( Counter::AH, 3, 1 ).spend( Counter::CL );
    step( 1, Trigger::Talk, 2003295, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003295 ).count( Counter::AH, 3, 2 ).spend( Counter::CL );
    step( 1, Trigger::Talk, 2003296, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003296 ).count( Counter::AH, 3, 3 ).spend( Counter::CL );
    step( 1, Trigger::Talk, 2003297, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003297 ).count( Counter::AH, 3, 4 ).spend( Counter::CL );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl309 );
