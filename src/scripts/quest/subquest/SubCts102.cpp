#include "quest/QuestRoute.h"

using namespace Sapphire;

// Out of Sight, Out of Mine
class SubCts102 : public ScriptAPI::QuestRoute
{
public:
  SubCts102() : QuestRoute( 66752 )
  {
    step( 0, Trigger::Talk, 1005524, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1002285, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 18 );
  }
};

EXPOSE_SCRIPT( SubCts102 );
