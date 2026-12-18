#include "quest/QuestRoute.h"

using namespace Sapphire;

// Way of the Marauder
class ClsExc020 : public ScriptAPI::QuestRoute
{
public:
  ClsExc020() : QuestRoute( 65847 )
  {
    step( 0, Trigger::Talk, 1000926, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000927, { prompt( 3 ) } );
    step( 2, Trigger::Kill, 347 ).count( Counter::AL, 3 );
    step( 2, Trigger::Kill, 338 ).count( Counter::BH, 3 );
    step( 2, Trigger::Kill, 49 ).count( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 4 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::HuntingLog );
  }
};

EXPOSE_SCRIPT( ClsExc020 );
