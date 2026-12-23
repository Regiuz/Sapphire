#include "quest/QuestRoute.h"

using namespace Sapphire;

// This Time's for Fun
class SubCts103 : public ScriptAPI::QuestRoute
{
public:
  SubCts103() : QuestRoute( 66946 )
  {
    step( 0, Trigger::Talk, 1005524, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008697, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 21 );
  }
};

EXPOSE_SCRIPT( SubCts103 );
