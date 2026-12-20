#include "quest/QuestRoute.h"

using namespace Sapphire;

// Feats of Strength
class GaiUsb701 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb701() : QuestRoute( 66432 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007715, { dialogue( 2 ) } ).ambush( 1, { 4291424, 4291425, 4291426 } ).countDefeats( Counter::AL, 0 );
    step( SeqFinish, Trigger::Talk, 1007715, { dialogue( 4 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006384, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb701 );
