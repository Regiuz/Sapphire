#include "quest/QuestRoute.h"

using namespace Sapphire;

// Way Down in the Hole
class SubWil066 : public ScriptAPI::QuestRoute
{
public:
  SubWil066() : QuestRoute( 65856 )
  {
    step( 0, Trigger::Talk, 1001578, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1002947, { dialogue( 2 ) } ).give( Counter::CL, 4 );
    step( 2, Trigger::Talk, 1002948, { prompt( 3 ), dialogue( 4 ) } ).count( Counter::AH, 4, 1 );
    step( 2, Trigger::Talk, 1002949, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::AH, 4, 2 );
    step( 2, Trigger::Talk, 1002950, { prompt( 9 ), dialogue( 10 ) } ).count( Counter::AH, 4, 3 );
    step( 2, Trigger::Talk, 1002951, { prompt( 12 ), dialogue( 13 ) } ).count( Counter::AH, 4, 4 );
    step( 3, Trigger::Talk, 1002947, { dialogue( 15 ) } );
    step( 4, Trigger::Talk, 1002955, { prompt( 17 ) } ).challenge( 18 );
    step( 6, Trigger::Talk, 1002947, { dialogue( 27 ) } );
    step( SeqFinish, Trigger::Talk, 1001353, { rewards( 28 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::InnRoom );
  }
};

EXPOSE_SCRIPT( SubWil066 );
