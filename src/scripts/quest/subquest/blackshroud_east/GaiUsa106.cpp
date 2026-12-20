#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sylph Says
class GaiUsa106 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa106() : QuestRoute( 66256 )
  {
    step( 0, Trigger::Talk, 1006190, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006190, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::Emote, 1006190, { dialogue( 3 ) } ).when( 28 );
    step( 1, Trigger::Emote, 1006190, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1006190, { dialogue( 5 ) } ).withoutProgress();
    step( 2, Trigger::Emote, 1006190, { dialogue( 6 ) } ).when( 44 );
    step( 2, Trigger::Emote, 1006190, { dialogue( 7 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006190, { dialogue( 8 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Emote, 1006190, { rewards( 9 ) } ).when( 29 );
    step( SeqFinish, Trigger::Emote, 1006190, { dialogue( 10 ) } ).withoutProgress();
  }
};

EXPOSE_SCRIPT( GaiUsa106 );
