#include "../GuardedObjective.h"

using namespace Sapphire;

// Slimy Hollows
class SubFst054 : public ScriptAPI::GuardedObjective
{
public:
  SubFst054() : GuardedObjective( 65696, 1000494, 1000494, 4, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() != Seq1 )
      return FieldQuest::onTalk( quest, player, actorId );

    for( uint8_t i = 0; i < sites.size(); ++i )
    {
      if( actorId == sites[ i ].object && !quest.getBitFlag8( i + 1 ) )
        eventMgr().playQuestScene( player, getId(), i + 1, NONE );
    }
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() != Seq1 )
      return;

    for( uint8_t i = 0; i < sites.size(); ++i )
    {
      if( actorId != sites[ i ].object || quest.getBitFlag8( i + 1 ) )
        continue;

      eventMgr().playQuestScene( player, getId(), 100 - i * 2, NONE,
        [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode == Common::EVENT_SCENE_SUCCESS && quest.getSeq() == Seq1 )
            summon( quest, player, sites[ i ].slugs, i * 2 );
        } );
      return;
    }
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 )
      return;

    for( uint8_t i = 0; i < sites.size(); ++i )
    {
      if( !credit( quest, player, bnpc, sites[ i ].slugs, i * 2 ) )
        continue;

      const bool cleared = quest.getBitFlag16( i * 2 + 1 ) && quest.getBitFlag16( i * 2 + 2 );
      ( quest.*sites[ i ].counter )( cleared ? 2 : 1 );
      if( !cleared )
        return;

      quest.setBitFlag8( i + 1, true );
      const auto count = static_cast< uint8_t >( quest.getUI8AH() + 1 );
      quest.setUI8AH( count );
      quest.setUI8DL( 3 - count );
      eventMgr().sendEventNotice( player, getId(), 0, 2, count, 3 );
      if( count == 3 )
        quest.setSeq( SeqFinish );
      return;
    }
  }

private:
  struct Site
  {
    uint32_t object;
    std::array< uint32_t, 2 > slugs;
    void ( World::Quest::*counter )( uint8_t );
  };

  static constexpr std::array< Site, 3 > sites{ {
    { 2000043, { 1886902, 1886903 }, &World::Quest::setUI8AL },
    { 2000044, { 1887083, 1887164 }, &World::Quest::setUI8BL },
    { 2000045, { 1887165, 1887166 }, &World::Quest::setUI8CL }
  } };

  void accept( World::Quest& quest ) override
  {
    quest.setUI8DL( 3 );
    quest.setSeq( Seq1 );
  }
};

EXPOSE_SCRIPT( SubFst054 );
