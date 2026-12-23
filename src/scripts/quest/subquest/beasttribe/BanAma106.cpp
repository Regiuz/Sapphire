#include "quest/QuestRoute.h"

using namespace Sapphire;

// Smothering Instinct
class BanAma106 : public ScriptAPI::QuestRoute
{
public:
  BanAma106() : QuestRoute( 66763 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 5 );
    step( 1, Trigger::Talk, 2003066, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003066 ).count( Counter::AH, 5, 1 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003060, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003060 ).count( Counter::AH, 5, 2 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003061, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003061 ).count( Counter::AH, 5, 3 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003062, { dialogue( 9, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003062 ).count( Counter::AH, 5, 4 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003063, { dialogue( 11, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003063 ).count( Counter::AH, 5, 5 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003064, { dialogue( 13, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003064 ).count( Counter::AH, 5, 6 ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003065, { dialogue( 15, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003065 ).count( Counter::AH, 5, 7 ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( BanAma106 );
