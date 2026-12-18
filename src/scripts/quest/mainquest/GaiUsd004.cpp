#include "quest/QuestRoute.h"
#include <ContentFinder/DutyProgress.h>

using namespace Sapphire;

// In a Titan Spot
class GaiUsd004 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd004() : QuestRoute( 66694 )
  {
    step( 0, Trigger::Talk, 1007533, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003281, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 2002583, { rewards( 4 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20005 );
  }
};

EXPOSE_SCRIPT( GaiUsd004 );
