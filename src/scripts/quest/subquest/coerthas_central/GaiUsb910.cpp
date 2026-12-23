#include "quest/QuestRoute.h"

using namespace Sapphire;

// Run, Fido, Run
class GaiUsb910 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb910() : QuestRoute( 66469 )
  {
    step( 0, Trigger::Talk, 1006457, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002164, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002164, { dialogue( 3 ) } ).ambush( 1, { 4293228, 4293229 } ).countDefeats( Counter::AL, 0 );
    step( SeqFinish, Trigger::Talk, 1006457, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb910 );
