#include "quest/QuestRoute.h"

using namespace Sapphire;

// Minority Rapport
class GaiUsb107 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb107() : QuestRoute( 66362 )
  {
    step( 0, Trigger::Talk, 1006290, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006294, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb107 );
