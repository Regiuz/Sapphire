#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ghosts of Amdapor
class SubFst900 : public ScriptAPI::QuestRoute
{
public:
  SubFst900() : QuestRoute( 66671 )
  {
    step( 0, Trigger::Talk, 1005021, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007574, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 14 );
  }
};

EXPOSE_SCRIPT( SubFst900 );
