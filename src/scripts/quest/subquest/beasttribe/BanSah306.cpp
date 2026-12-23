#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Tail's the Best Part
class BanSah306 : public ScriptAPI::QuestRoute
{
public:
  BanSah306() : QuestRoute( 66941 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 139 ).when( 1831 ).count( Counter::BH, 1 ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003833 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 1, { 4631504, 4681329, 4681330 } ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003834 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 4, { 4631508, 4681332, 4681333 } ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003835 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 7, { 4631511, 4681334, 4681335 } ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003836 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 10, { 4631515, 4681336, 4681337 } ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003837 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 13, { 4631518, 4681338, 4681339 } ).give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 2003864, { dialogue( 64, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003864 ).count( Counter::AH, 1, 1 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 3, Trigger::Talk, 2003865, { dialogue( 66, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003865 ).count( Counter::AH, 1, 2 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 3, Trigger::Talk, 2003866, { dialogue( 68, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003866 ).count( Counter::AH, 1, 3 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 3, Trigger::Talk, 2003867, { dialogue( 70, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003867 ).count( Counter::AH, 1, 4 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( 3, Trigger::Talk, 2003868, { dialogue( 72, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003868 ).count( Counter::AH, 1, 5 ).give( Counter::BH, 1 ).spend( Counter::DH );
    step( SeqFinish, Trigger::Talk, 1005940, { prompt( 85 ), rewards( 86 ) } );
  }
};

EXPOSE_SCRIPT( BanSah306 );
