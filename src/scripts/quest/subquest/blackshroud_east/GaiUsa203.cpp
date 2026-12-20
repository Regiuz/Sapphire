#include "quest/QuestRoute.h"

using namespace Sapphire;

// Druthers House Rules
class GaiUsa203 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa203() : QuestRoute( 66262 )
  {
    step( 0, Trigger::Talk, 1000590, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2001925, { dialogue( 2 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2001926, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2001926, { dialogue( 5 ) } ).spend( Counter::BH );
    step( 3, Trigger::Talk, 2001927, { dialogue( 6 ) } ).interact( 1 );
    step( 4, Trigger::Talk, 2001928, { dialogue( 7 ) } ).interact( 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1002934, { dialogue( 10 ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 1002934, { dialogue( 11 ) } ).spend( Counter::BL );
    step( 5, Trigger::Talk, 1002935, { dialogue( 12 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1002935, { dialogue( 14 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1000590, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa203 );
