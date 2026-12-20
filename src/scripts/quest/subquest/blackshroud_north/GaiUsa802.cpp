#include "quest/QuestRoute.h"

using namespace Sapphire;

// Seeing Eye to Winged Eye
class GaiUsa802 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa802() : QuestRoute( 66322 )
  {
    step( 0, Trigger::Talk, 1006242, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2001982, { dialogue( 3 ) } ).interact( 41 ).ambush( 1, { 4285321 } );
    step( SeqFinish, Trigger::Talk, 1006242, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa802 );
