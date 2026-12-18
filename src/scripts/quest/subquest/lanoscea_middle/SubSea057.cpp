#include "quest/QuestRoute.h"

using namespace Sapphire;

// Just Deserts
class SubSea057 : public ScriptAPI::QuestRoute
{
public:
  SubSea057() : QuestRoute( 66005 )
  {
    step( 0, Trigger::Talk, 1002626, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1002633, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002645, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1002646, { dialogue( 5 ) } );
    step( 4, Trigger::Talk, 1002647, { prompt( 19 ) } ).challenge( 29 );
    step( 6, Trigger::Talk, 1002626, { dialogue( 27 ) } );
    step( 7, Trigger::Talk, 1002626, { dialogue( 29 ) } );
    step( SeqFinish, Trigger::Talk, 1000972, { rewards( 30 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::InnRoom );
  }
};

EXPOSE_SCRIPT( SubSea057 );
