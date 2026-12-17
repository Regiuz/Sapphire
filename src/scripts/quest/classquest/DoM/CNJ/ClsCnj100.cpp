#include "../../../subquest/HuntQuest.h"

using namespace Sapphire;

// My First Cane
class ClsCnj100 : public ScriptAPI::HuntQuest
{
public:
  ClsCnj100() : HuntQuest( 65747, 1000692, { { { 37 }, { 49 }, { 47, 47 } } }, 3, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() == Common::ClassJob::Conjurer )
      HuntQuest::onTalk( quest, player, actorId );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( player.getClass() == Common::ClassJob::Conjurer )
      HuntQuest::onBNpcKill( quest, bnpc, player );
  }
};

EXPOSE_SCRIPT( ClsCnj100 );
