#include "quest/QuestRoute.h"

using namespace Sapphire;

// Just Tooling Around
class SubCts808 : public ScriptAPI::QuestRoute
{
public:
  SubCts808() : QuestRoute( 66959 )
  {
    step( 0, Trigger::Talk, 1006971, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006971, { rewards( 2 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == SeqFinish )
    {
      const auto job = player.getClass();
      const auto tool = player.getItemAt( Common::GearSet0, Common::GearSetSlot::MainHand );
      if( job < Common::ClassJob::Carpenter || job > Common::ClassJob::Fisher || !tool || tool->getItemLevel() < 50 )
        return;
    }
    QuestRoute::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( SubCts808 );
