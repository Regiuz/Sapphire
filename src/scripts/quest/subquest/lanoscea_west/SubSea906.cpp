#include "quest/QuestRoute.h"

using namespace Sapphire;

// Simply the Hest
class SubSea906 : public ScriptAPI::QuestRoute
{
public:
  SubSea906() : QuestRoute( 65595 )
  {
    step( 0, Trigger::Talk, 1001788, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004745, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 10001 );
  }
};

EXPOSE_SCRIPT( SubSea906 );
