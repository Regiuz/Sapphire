#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wake of Destruction
class ClsExc100 : public ScriptAPI::QuestRoute
{
public:
  ClsExc100() : QuestRoute( 65850 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 5 ).when( 408 ).count( Counter::AL, 3 );
    step( 2, Trigger::Talk, 1000927, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 2000286, { dialogue( 4 ) } )
      .interact( 16 )
      .ambush( 1, { 3633023, 4087070, 4087071, 4087072 } );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 6 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::GearSets );
  }
};

EXPOSE_SCRIPT( ClsExc100 );
