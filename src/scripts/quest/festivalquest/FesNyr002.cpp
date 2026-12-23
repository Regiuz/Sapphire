#include "quest/QuestRoute.h"

using namespace Sapphire;

// Turn Around, Beautiful
class FesNyr002 : public ScriptAPI::QuestRoute
{
public:
  FesNyr002() : QuestRoute( 66829 )
  {
    step( 0, Trigger::Talk, 1005658, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005659, { dialogue( 3 ) } ).wear( 6964, 4 );
    step( 2, Trigger::AreaEmote, 4509926, { dialogue( 6 ) } ).when( 45 ).wear( 6964, 7 );
    step( 3, Trigger::Talk, 1005668, { dialogue( 10 ) } ).wear( 6964, 11 );
    step( 4, Trigger::Talk, 1005659, { dialogue( 13 ) } ).wear( 6964, 14 );
    step( 5, Trigger::AreaEmote, 4510878, { dialogue( 16 ) } ).when( 34 ).wear( 6964, 17 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1005659, { dialogue( 20 ) } ).wear( 6964, 21 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005658, { prompt( 22 ), rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr002 );
