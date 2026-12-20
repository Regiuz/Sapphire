#include "quest/QuestRoute.h"

using namespace Sapphire;

// Going for Gold
class GaiUsc702 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc702() : QuestRoute( 66550 )
  {
    step( 0, Trigger::Talk, 1005021, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007625, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 5 );
  }
};

EXPOSE_SCRIPT( GaiUsc702 );
