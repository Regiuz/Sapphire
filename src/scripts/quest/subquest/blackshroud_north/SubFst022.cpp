#include "../SearchAmbushQuest.h"

using namespace Sapphire;

// Harriers of the Hedgetree
class SubFst022 : public ScriptAPI::SearchAmbushQuest
{
public:
  SubFst022() : SearchAmbushQuest( 65633, Eadbert, 2000008, 1450088, SeqFinish )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == SeqFinish && actorId == Eadbert )
      eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR, bindSceneReturn( &SubFst022::onReward ) );
    else
      SearchAmbushQuest::onTalk( quest, player, actorId );
  }

private:
  static constexpr uint32_t Eadbert = 1000640;
};

EXPOSE_SCRIPT( SubFst022 );
