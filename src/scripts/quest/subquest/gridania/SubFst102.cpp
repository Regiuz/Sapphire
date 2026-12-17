#include "../FieldQuest.h"

using namespace Sapphire;

// Call of the Sea
class SubFst102 : public ScriptAPI::FieldQuest
{
public:
  SubFst102() : FieldQuest( 66209, 1002829, 1000972, 1, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == SeqFinish && actorId == 1002829 )
      eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

private:
  void accept( World::Quest& quest ) override
  {
    quest.setSeq( SeqFinish );
  }
};

EXPOSE_SCRIPT( SubFst102 );
