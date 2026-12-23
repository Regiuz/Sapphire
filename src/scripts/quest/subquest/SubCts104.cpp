#include "quest/QuestRoute.h"

using namespace Sapphire;

// Curds and Slay
class SubCts104 : public ScriptAPI::QuestRoute
{
public:
  SubCts104() : QuestRoute( 66947 )
  {
    step( 0, Trigger::Talk, 1006975, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006266, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006268, { rewards( 3 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20 );
  }
};

EXPOSE_SCRIPT( SubCts104 );
