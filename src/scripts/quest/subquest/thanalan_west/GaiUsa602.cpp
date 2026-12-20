#include "quest/QuestRoute.h"

using namespace Sapphire;

// Braving New Depths
class GaiUsa602 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa602() : QuestRoute( 66300 )
  {
    step( 0, Trigger::Talk, 1005021, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006220, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 9 );
  }
};

EXPOSE_SCRIPT( GaiUsa602 );
