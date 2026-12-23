#include "quest/QuestRoute.h"

using namespace Sapphire;

// Living on the Edge
class GaiUsc014 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc014() : QuestRoute( 66487 )
  {
    step( 0, Trigger::Talk, 1006488, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2002186 ).interact( 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006701, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006489, { prompt( 6 ), dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1006488, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc014 );
