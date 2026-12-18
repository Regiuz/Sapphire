#include "quest/subquest/FieldQuest.h"

using namespace Sapphire;

// Spear of the Fearless
class ClsLnc001 : public ScriptAPI::FieldQuest
{
public:
  ClsLnc001() : FieldQuest( 65583, Ywain, Ywain, 10 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    if( actorId == Ywain )
    {
      if( quest.getSeq() == Seq0 )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &ClsLnc001::onStart ) );
      else if( quest.getSeq() == Seq2 )
        eventMgr().playQuestScene( player, getId(), 5, HIDE_HOTBAR, bindSceneReturn( &ClsLnc001::onBriefing ) );
      else if( quest.getSeq() == SeqFinish )
        FieldQuest::onTalk( quest, player, actorId );
    }
    else if( quest.getSeq() == Seq1 )
    {
      for( uint8_t i = 0; i < Nests.size(); ++i )
      {
        if( actorId == Nests[ i ].object && !quest.getBitFlag8( i + 1 ) )
          eventMgr().playQuestScene( player, getId(), 1 + i, NONE );
      }
    }
    else if( quest.getSeq() == SearchPillars )
    {
      for( uint8_t i = 0; i < Pillars.size(); ++i )
      {
        if( actorId != Pillars[ i ].object || quest.getBitFlag8( i + 1 ) )
          continue;

        eventMgr().eventActionStart( player, getId(), 15,
          [ this, i ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
          {
            eventMgr().playQuestScene( player, eventId, 92 - 2 * i, NONE,
              [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result ) {
                if( quest.getSeq() == SearchPillars && result.errorCode == Common::EVENT_SCENE_SUCCESS )
                  spawnEnemy( player, Pillars[ i ].enemy );
              } );
          }, nullptr, 0 );
        return;
      }
    }
    else if( quest.getSeq() == ReportToJillian && actorId == Jillian )
    {
      // Jillian speaks before scene 9 fades out for CUT_SCENE_01.
      eventMgr().playQuestScene( player, getId(), 9, HIDE_HOTBAR | CONDITION_CUTSCENE, bindSceneReturn( &ClsLnc001::onReport ) );
    }
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() != Seq1 || player.getClass() != Common::ClassJob::Lancer )
      return;

    for( uint8_t i = 0; i < Nests.size(); ++i )
    {
      if( Nests[ i ].object != actorId || quest.getBitFlag8( i + 1 ) )
        continue;

      eventMgr().playQuestScene( player, getId(), 100 - 2 * i, NONE,
        [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result ) {
          if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
            return;

          for( uint8_t j = 0; j < 2; ++j )
          {
            if( !quest.getBitFlag16( 2 * i + j + 1 ) )
              spawnEnemy( player, Nests[ i ].enemies[ j ] );
          }
        } );
      return;
    }
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( bnpc.getTriggerOwnerId() != player.getId() || player.getClass() != Common::ClassJob::Lancer )
      return;

    if( quest.getSeq() == Seq1 )
    {
      for( uint8_t i = 0; i < Nests.size(); ++i )
      {
        for( uint8_t j = 0; j < 2; ++j )
        {
          const auto bit = static_cast< uint8_t >( 2 * i + j + 1 );
          if( bnpc.getLayoutId() != Nests[ i ].enemies[ j ] || quest.getBitFlag16( bit ) )
            continue;

          // Retain partial pairs across a disconnect. Only a cleared nest counts.
          quest.setBitFlag16( bit, true );
          const uint8_t count = quest.getBitFlag16( 2 * i + 1 ) + quest.getBitFlag16( 2 * i + 2 );
          switch( i )
          {
            case 0: quest.setUI8AL( count ); break;
            case 1: quest.setUI8BH( count ); break;
            case 2: quest.setUI8BL( count ); break;
            case 3: quest.setUI8CH( count ); break;
          }
          if( count == 2 )
            completeSite( quest, player, i, 2, Seq2 );
          return;
        }
      }
    }
    else if( quest.getSeq() == SearchPillars )
    {
      for( uint8_t i = 0; i < Pillars.size(); ++i )
      {
        if( bnpc.getLayoutId() == Pillars[ i ].enemy && !quest.getBitFlag8( i + 1 ) )
          completeSite( quest, player, i, 3, ReportToJillian );
      }
    }
  }

private:
  static constexpr uint32_t Ywain = 1000254;
  static constexpr uint32_t Jillian = 1000251;
  static constexpr uint32_t JillianReturn = 3927442; // POPRANGE_ACTOR1 in Old Gridania
  static constexpr uint8_t SearchPillars = 3;
  static constexpr uint8_t ReportToJillian = 4;

  struct Nest
  {
    uint32_t object;
    uint32_t enemies[ 2 ];
  };

  struct Pillar
  {
    uint32_t object;
    uint32_t enemy;
  };

  static constexpr std::array< Nest, 4 > Nests{ {
    { 2000908, { 3776272, 3776273 } },
    { 2000909, { 3776274, 3776275 } },
    { 2000910, { 3776276, 3776277 } },
    { 2000911, { 3776278, 3776279 } }
  } };

  static constexpr std::array< Pillar, 3 > Pillars{ {
    { 2000914, 3777647 }, { 2000915, 3777652 }, { 2000916, 3777654 }
  } };

  void completeSite( World::Quest& quest, Entity::Player& player, uint8_t index, uint8_t required, uint8_t nextSeq )
  {
    quest.setBitFlag8( index + 1, true );
    const auto count = static_cast< uint8_t >( quest.getUI8AH() + 1 );
    quest.setUI8AH( count );
    eventMgr().sendEventNotice( player, getId(), quest.getSeq() - 1, 2, count, required );
    if( count == required )
    {
      quest.setUI8A( 0 );
      quest.setUI8B( 0 );
      quest.setUI8C( 0 );
      quest.setUI8E( 0 );
      quest.setUI8F( 0 );
      quest.setSeq( nextSeq );
    }
  }

  void onStart( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq0 && confirmed( result ) )
    {
      quest.setUI8CL( 1 );
      quest.setSeq( Seq1 );
    }
  }

  void onBriefing( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      quest.setSeq( SearchPillars );
  }

  void onReport( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != ReportToJillian || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    quest.setSeq( SeqFinish );
    // The client skips the automatic fade-in. The return warp restores the view
    // and leaves Ywain's reward dialogue for the next interaction.
    if( player.getTerritoryTypeId() == 133 )
      warpMgr().requestPopRange( player, Common::WarpType::WARP_TYPE_NORMAL, JillianReturn );
  }
};

EXPOSE_SCRIPT( ClsLnc001 );
