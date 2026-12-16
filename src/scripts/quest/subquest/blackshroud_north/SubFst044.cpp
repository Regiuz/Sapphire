#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

using namespace Sapphire;

// A Glim Harvest
class SubFst044 : public ScriptAPI::QuestScript
{
public:
  SubFst044() : QuestScript( 65731 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == Linyeve )
    {
      if( quest.getSeq() == Seq0 )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &SubFst044::onOffer ) );
      else if( quest.getSeq() == SeqFinish )
        eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR, bindSceneReturn( &SubFst044::onTrade ) );
    }
    else if( actorId == Glimshroom && quest.getSeq() == Seq1 )
    {
      eventMgr().eventActionStart( player, getId(), EventActionSearch,
        [ this ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
        {
          eventMgr().playQuestScene( player, eventId, 1, NONE, bindSceneReturn( &SubFst044::onGather ) );
        }, nullptr, 0 );
    }
  }

private:
  enum Sequence : uint8_t
  {
    Seq0 = 0,
    Seq1 = 1,
    SeqFinish = 255,
  };

  static constexpr uint32_t Linyeve = 1000671;
  static constexpr uint32_t Glimshroom = 2000145;
  static constexpr uint32_t EventActionSearch = 1;

  void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      quest.setSeq( Seq1 );
  }

  void onGather( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    quest.setUI8BH( 1 );
    quest.setSeq( SeqFinish );
  }

  void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    if( result.getResult( 0 ) == 1 )
      eventMgr().playQuestScene( player, getId(), 98, HIDE_HOTBAR, bindSceneReturn( &SubFst044::onReward ) );
    else
      eventMgr().playQuestScene( player, getId(), 97, NONE );
  }

  void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == SeqFinish && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      player.finishQuest( getId(), result.getResult( 1 ) );
  }
};

EXPOSE_SCRIPT( SubFst044 );
