#include "../FieldQuest.h"

using namespace Sapphire;

// Roof Riders
class GaiUsa102 : public ScriptAPI::FieldQuest
{
public:
  GaiUsa102() : FieldQuest( 66252, 1000557, 1000587, 13, TurnIn::Trade )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq2 && actorId == 1000557 )
      eventMgr().playQuestScene( player, getId(), 10, HIDE_HOTBAR, bindSceneReturn( &GaiUsa102::onTradeCane ) );
    else if( quest.getSeq() == Seq1 && actorId >= 2001909 && actorId <= 2001912 )
    {
      const auto site = static_cast< uint8_t >( actorId - 2001909 );
      if( quest.getBitFlag8( site + 1 ) )
        return;

      search( player, 1, 3 + site * 2,
        [ this, site ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 || quest.getBitFlag8( site + 1 ) )
            return;
          quest.setBitFlag8( site + 1, true );
          const auto count = static_cast< uint8_t >( quest.getUI8AL() + 1 );
          quest.setUI8AL( count );
          quest.setUI8BL( std::min< uint8_t >( count, 3 ) );
          eventMgr().sendEventNotice( player, getId(), 0, 2, count, 4 );
          if( count == 4 )
          {
            quest.setUI8AL( 0 );
            quest.setUI8BH( 1 );
            quest.setSeq( Seq2 );
          }
        } );
    }
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

private:
  void onTradeCane( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && confirmed( result ) )
      eventMgr().playQuestScene( player, getId(), 11, HIDE_HOTBAR, bindSceneReturn( &GaiUsa102::onIdentify ) );
  }

  void onIdentify( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
    {
      quest.setUI8BL( 0 );
      quest.setSeq( SeqFinish );
    }
  }
};

EXPOSE_SCRIPT( GaiUsa102 );
