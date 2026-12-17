#include "../FieldQuest.h"

using namespace Sapphire;

// The Trees Have Eyes
class GaiUsa205 : public ScriptAPI::FieldQuest
{
public:
  GaiUsa205() : FieldQuest( 66264, 1000594, 1000594, 14 )
  {
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 )
      return;

    if( bnpc.getBNpcBaseId() == 3 && bnpc.getBNpcNameId() == 3 && quest.getUI8BL() < 4 )
    {
      quest.setUI8BL( quest.getUI8BL() + 1 );
      eventMgr().sendEventNotice( player, getId(), 0, 2, quest.getUI8BL(), 4 );
    }
    else if( bnpc.getBNpcBaseId() == 23 && bnpc.getBNpcNameId() == 23 && quest.getUI8CH() < 2 )
    {
      quest.setUI8CH( quest.getUI8CH() + 1 );
      eventMgr().sendEventNotice( player, getId(), 1, 2, quest.getUI8CH(), 2 );
    }

    if( quest.getUI8BL() == 4 && quest.getUI8CH() == 2 )
    {
      quest.setUI8BH( 4 );
      quest.setUI8BL( 2 );
      quest.setUI8CH( 0 );
      quest.setSeq( Seq2 );
    }
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId != Treant )
      return FieldQuest::onTalk( quest, player, actorId );

    if( quest.getSeq() == Seq2 || quest.getSeq() == Seq3 )
      eventMgr().playQuestScene( player, getId(), quest.getSeq() == Seq2 ? 2 : 4, HIDE_HOTBAR,
                                 bindSceneReturn( &GaiUsa205::onOffering ) );
    else if( quest.getSeq() == Seq4 )
      eventMgr().playQuestScene( player, getId(), 8, NONE );
  }

  void onEmote( World::Quest& quest, uint64_t actorId, uint32_t emoteId, Entity::Player& player ) override
  {
    if( quest.getSeq() == Seq4 && actorId == Treant && emoteId == Kneel )
      eventMgr().playQuestScene( player, getId(), 9, NONE, bindSceneReturn( &GaiUsa205::onKneel ) );
  }

private:
  static constexpr uint32_t Treant = 2002258;
  static constexpr uint32_t Kneel = 19;

  void onOffering( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( confirmed( result ) && ( quest.getSeq() == Seq2 || quest.getSeq() == Seq3 ) )
      eventMgr().playQuestScene( player, getId(), quest.getSeq() == Seq2 ? 3 : 5, NONE,
                                 bindSceneReturn( &GaiUsa205::onPlace ) );
  }

  void onPlace( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    if( quest.getSeq() == Seq2 || quest.getSeq() == Seq3 )
    {
      quest.setUI8BH( quest.getUI8BL() );
      quest.setUI8BL( 0 );
      quest.setSeq( quest.getSeq() == Seq2 ? Seq3 : Seq4 );
    }
  }

  void onKneel( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq4 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      quest.setSeq( SeqFinish );
  }
};

EXPOSE_SCRIPT( GaiUsa205 );
