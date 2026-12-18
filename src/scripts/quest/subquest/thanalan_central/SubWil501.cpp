#include "quest/QuestRoute.h"

using namespace Sapphire;

// Waking the Spirit
class SubWil501 : public ScriptAPI::QuestRoute
{
public:
  SubWil501() : QuestRoute( 66175 )
  {
    step( 0, Trigger::Talk, 1001427, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001427, { rewards( 1 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::MateriaMelding );
  }
};

EXPOSE_SCRIPT( SubWil501 );
