#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fire-spitting Image
class BanAma306 : public ScriptAPI::QuestRoute
{
public:
  BanAma306() : QuestRoute( 66783 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2457 ).when( 2303 ).count( Counter::BH, 2 ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2002918, { prompt( 3 ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( BanAma306 );
