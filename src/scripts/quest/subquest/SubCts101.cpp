#include "quest/QuestRoute.h"

using namespace Sapphire;

// Maniac Manor
class SubCts101 : public ScriptAPI::QuestRoute
{
public:
  SubCts101() : QuestRoute( 66751 )
  {
    step( 0, Trigger::Talk, 1005523, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006263, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 2003023, { rewards( 4 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 19 );
  }
};

EXPOSE_SCRIPT( SubCts101 );
