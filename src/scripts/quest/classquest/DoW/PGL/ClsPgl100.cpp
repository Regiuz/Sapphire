#include "quest/QuestRoute.h"

using namespace Sapphire;

// Burning Up the Quarter Malm
class ClsPgl100 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl100() : QuestRoute( 66091 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } );
    step( 1, Trigger::Hit, 2001718 ).when( 53 ).count( Counter::AH, 5, 1 );
    step( 1, Trigger::Hit, 2001719 ).when( 53 ).count( Counter::AH, 5, 2 );
    step( 1, Trigger::Hit, 2001720 ).when( 53 ).count( Counter::AH, 5, 3 );
    step( 1, Trigger::Hit, 2001721 ).when( 53 ).count( Counter::AH, 5, 4 );
    step( 1, Trigger::Hit, 2001722 ).when( 53 ).count( Counter::AH, 5, 5 );
    step( 2, Trigger::Talk, 1003817, { dialogue( 27 ) } );
    step( 3, Trigger::Hit, 771 ).when( 56 ).count( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 47 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::GearSets );
  }
};

EXPOSE_SCRIPT( ClsPgl100 );
