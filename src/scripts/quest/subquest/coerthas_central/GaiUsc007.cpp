#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blood Sacrifice
class GaiUsc007 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc007() : QuestRoute( 66480 )
  {
    step( 0, Trigger::Talk, 1006476, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006459 ).interact( 32 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006477, { prompt( 5 ), dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006476, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc007 );
