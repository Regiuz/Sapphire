#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forging the Spirit
class SubWil500 : public ScriptAPI::QuestRoute
{
public:
  SubWil500() : QuestRoute( 66174 )
  {
    step( 0, Trigger::Talk, 1001426, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001426, { rewards( 1 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setRewardFlag( Common::UnlockEntry::MateriaAssimilating );
  }
};

EXPOSE_SCRIPT( SubWil500 );
