#include "quest/QuestRoute.h"
#include <ContentFinder/DutyProgress.h>

using namespace Sapphire;

// In for Garuda Awakening
class GaiUsd003 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd003() : QuestRoute( 66693 )
  {
    step( 0, Trigger::Talk, 1007531, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000168, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 2002582, { rewards( 4 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20006 );
  }
};

EXPOSE_SCRIPT( GaiUsd003 );
