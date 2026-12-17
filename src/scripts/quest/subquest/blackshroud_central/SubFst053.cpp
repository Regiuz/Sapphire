#include "../GuardedObjective.h"

using namespace Sapphire;

// Lights Out
class SubFst053 : public ScriptAPI::GuardedObjective
{
public:
  SubFst053() : GuardedObjective( 65695, 1000503, 1000503, 2, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq1 && actorId == Destination )
      eventMgr().playQuestScene( player, getId(), 1, NONE );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() != Seq1 || actorId != Destination )
      return;

    eventMgr().playQuestScene( player, getId(), 100, NONE,
      [ this ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
      {
        if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
          summon( quest, player, Enemies );
      } );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 || !credit( quest, player, enemy, Enemies ) )
      return;

    uint8_t count = 0;
    for( uint8_t i = 1; i <= Enemies.size(); ++i )
      count += quest.getBitFlag16( i );
    quest.setUI8BH( count );
    if( count == Enemies.size() )
    {
      eventMgr().sendEventNotice( player, getId(), 0, 0 );
      quest.setUI8BH( 0 );
      quest.setUI8BL( 0 );
      quest.setBitFlag8( 1, false );
      quest.setSeq( SeqFinish );
    }
  }

private:
  static constexpr uint32_t Destination = 2000042;
  static constexpr std::array< uint32_t, 3 > Enemies{ 1943223, 1943224, 1943225 };

  void accept( World::Quest& quest ) override
  {
    quest.setUI8BL( 1 );
    quest.setSeq( Seq1 );
  }
};

EXPOSE_SCRIPT( SubFst053 );
