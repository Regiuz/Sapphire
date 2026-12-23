#include "quest/QuestRoute.h"

using namespace Sapphire;

// Better Ash than Blood
class BanSah205 : public ScriptAPI::QuestRoute
{
public:
  BanSah205() : QuestRoute( 66930 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 4 );
    step( 1, Trigger::Talk, 2003815, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003815 ).count( Counter::AH, 4, 1 ).spend( Counter::CL ).ambush( 1, { 4630867, 4630845, 4630846, 4630847 } );
    step( 1, Trigger::Talk, 2003816, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003816 ).count( Counter::AH, 4, 2 ).spend( Counter::CL ).ambush( 5, { 4630844, 4630868, 4630869, 4630871 } );
    step( 1, Trigger::Talk, 2003817, { dialogue( 22, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003817 ).count( Counter::AH, 4, 3 ).spend( Counter::CL ).ambush( 17, { 4630879, 4630881, 4630882, 4630884 } );
    step( 1, Trigger::Talk, 2003818, { dialogue( 32, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003818 ).count( Counter::AH, 4, 4 ).spend( Counter::CL ).ambush( 21, { 4630900, 4630886, 4630888, 4630890 } );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 43 ) } );
  }
};

EXPOSE_SCRIPT( BanSah205 );
