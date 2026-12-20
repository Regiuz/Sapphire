#include "quest/QuestRoute.h"

using namespace Sapphire;

// Terror at Fallgourd
class GaiUsa711 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa711() : QuestRoute( 66320 )
  {
    step( 0, Trigger::Talk, 1006688, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007417, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006240, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1006241, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1006240, { dialogue( 5 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 1006240, { prompt( 6 ), dialogue( 7 ) } ).deliver( { { 4674, 1 } } );
    step( SeqFinish, Trigger::Talk, 1006240, { dialogue( 8 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Emote, 1006240, { rewards( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).when( 35 );
  }
};

EXPOSE_SCRIPT( GaiUsa711 );
