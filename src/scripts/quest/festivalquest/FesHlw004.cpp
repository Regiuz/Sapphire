#include "quest/QuestRoute.h"

using namespace Sapphire;

// Monstrous Mummery
class FesHlw004 : public ScriptAPI::QuestRoute
{
public:
  FesHlw004() : QuestRoute( 66702 )
  {
    step( 0, Trigger::Talk, 1005480, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005478, { dialogue( 3 ) } ).wear( 6108, 4 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2002767, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002767, { dialogue( 7 ) } ).wear( 6108, 4 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2002768, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2002768, { dialogue( 9 ) } ).wear( 6108, 4 );
    step( 4, Trigger::Talk, 1005484, { dialogue( 11 ) } );
    step( 5, Trigger::Talk, 1005485, { dialogue( 14 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1000100, { dialogue( 17 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005480, { dialogue( 20, NONE ) } ).withoutProgress();
    step( SeqFinish, Trigger::UseItem, 1005480, { rewards( 21, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).wear( 6108, 22 );
  }
};

EXPOSE_SCRIPT( FesHlw004 );
