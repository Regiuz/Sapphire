#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fort of Fear offers the independent unlock alongside Shadows Uncast.
class GaiUsc404 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc404() : QuestRoute( 66515 )
  {
    step( 0, Trigger::Talk, 1006382, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006516, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 13 );
  }
};

EXPOSE_SCRIPT( GaiUsc404 );
