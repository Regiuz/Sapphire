#include "quest/QuestRoute.h"

using namespace Sapphire;

// Whorl of a Time
class GaiUsd018 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd018() : QuestRoute( 66949 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003281, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1005409, { rewards( 3 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20018 );
  }
};

EXPOSE_SCRIPT( GaiUsd018 );
