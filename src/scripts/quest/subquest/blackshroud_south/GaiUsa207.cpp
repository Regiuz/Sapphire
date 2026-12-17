#include "../GuardedObjective.h"

using namespace Sapphire;

// Occupational Hazards
class GaiUsa207 : public ScriptAPI::GuardedObjective
{
public:
  GaiUsa207() : GuardedObjective( 66266, 1006191, 1006191, 6 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == 1000438 && ( quest.getSeq() == Seq1 || quest.getSeq() == Seq3 ) )
      eventMgr().playQuestScene( player, getId(), quest.getSeq() == Seq1 ? 2 : 5, HIDE_HOTBAR,
                                 bindSceneReturn( &GaiUsa207::onIrielle ) );
    else if( actorId == 2002459 && quest.getSeq() == Seq2 )
      search( player, 1, 4, bindSceneReturn( &GaiUsa207::onSearch ) );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq2 || !credit( quest, player, bnpc, chigoes ) )
      return;

    quest.setUI8AL( quest.getUI8AL() + 1 );
    if( quest.getUI8AL() == chigoes.size() )
    {
      quest.setBitFlag8( 1, true );
      quest.setUI8AL( 0 );
      quest.setSeq( Seq3 );
    }
  }

private:
  static constexpr std::array< uint32_t, 5 > chigoes{ 4309478, 4309481, 4309485, 4309486, 4309487 };

  void onIrielle( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( result.errorCode == Common::EVENT_SCENE_SUCCESS && ( quest.getSeq() == Seq1 || quest.getSeq() == Seq3 ) )
      quest.setSeq( quest.getSeq() == Seq1 ? Seq2 : SeqFinish );
  }

  void onSearch( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      summon( quest, player, chigoes );
  }
};

EXPOSE_SCRIPT( GaiUsa207 );
