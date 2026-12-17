#include "../FieldQuest.h"

using namespace Sapphire;

// Masher for a Day
class GaiUsa611 : public ScriptAPI::FieldQuest
{
public:
  GaiUsa611() : FieldQuest( 66309, 1000340, 1006238, 12, TurnIn::Trade )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq1 )
    {
      for( uint8_t i = 0; i < spices.size(); ++i )
      {
        if( actorId != spices[ i ] || quest.getBitFlag8( i + 1 ) )
          continue;

        search( player, 32, 3 + i * 2,
          [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
          {
            if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 || quest.getBitFlag8( i + 1 ) )
              return;

            quest.setBitFlag8( i + 1, true );
            quest.setUI8AL( quest.getBitFlag8( 1 ) );
            quest.setUI8BH( quest.getBitFlag8( 2 ) );
            quest.setUI8BL( quest.getBitFlag8( 3 ) );
            quest.setUI8CH( quest.getUI8AL() );
            quest.setUI8CL( quest.getUI8BH() );
            quest.setUI8DH( quest.getUI8BL() );
            eventMgr().sendEventNotice( player, getId(), i, 0, 0, 0 );
            if( quest.getUI8AL() && quest.getUI8BH() && quest.getUI8BL() )
            {
              quest.setUI8AL( 0 );
              quest.setUI8CL( 0 );
              quest.setUI8DH( 0 );
              quest.setSeq( Seq2 );
            }
          } );
        return;
      }
    }
    else if( quest.getSeq() == Seq2 && actorId == 2001976 )
      eventMgr().playQuestScene( player, getId(), 8, HIDE_HOTBAR, bindSceneReturn( &GaiUsa611::onTradeSpices ) );
    else if( quest.getSeq() == Seq3 && actorId == 1000341 )
      eventMgr().playQuestScene( player, getId(), 10, HIDE_HOTBAR, bindSceneReturn( &GaiUsa611::onSauce ) );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

private:
  static constexpr std::array< uint32_t, 3 > spices{ 2001975, 2002281, 2002282 };

  void onTradeSpices( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && confirmed( result ) )
      eventMgr().playQuestScene( player, getId(), 9, NONE, bindSceneReturn( &GaiUsa611::onMix ) );
  }

  void onMix( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
    {
      quest.setUI8B( 0 );
      quest.setUI8C( 0 );
      quest.setSeq( Seq3 );
    }
  }

  void onSauce( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq3 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
    {
      quest.setUI8BH( 1 );
      quest.setSeq( SeqFinish );
    }
  }
};

EXPOSE_SCRIPT( GaiUsa611 );
