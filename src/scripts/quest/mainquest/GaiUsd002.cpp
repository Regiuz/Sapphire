#include "quest/QuestRoute.h"
#include <ContentFinder/DutyProgress.h>

using namespace Sapphire;

// Ifrit Bleeds, We Can Kill It
class GaiUsd002 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd002() : QuestRoute( 66584 )
  {
    step( 0, Trigger::Talk, 1007534, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004576, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 2002581, { rewards( 4 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 20004 );
  }
};

EXPOSE_SCRIPT( GaiUsd002 );
