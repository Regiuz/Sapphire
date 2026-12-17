#include "../FieldQuest.h"

using namespace Sapphire;

// He's Got a Ticket to Ride
class SubFst122 : public ScriptAPI::FieldQuest
{
public:
  SubFst122() : FieldQuest( 66964, 1000373, 1000373, 14 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId != Raimondaux )
      return FieldQuest::onTalk( quest, player, actorId );

    const auto seq = quest.getSeq();
    if( seq == 1 || seq == 4 )
      advance( player, seq, seq == 1 ? 2 : 7 );
    else if( seq == 6 )
      eventMgr().playQuestScene( player, getId(), 10, HIDE_HOTBAR, bindSceneReturn( &SubFst122::onTicket ) );
    else if( seq == 2 || seq == 3 || seq == 5 || seq == 7 )
      eventMgr().playQuestScene( player, getId(), steps[ seq ].hint, HIDE_HOTBAR );
  }

  void onSay( World::Quest& quest, Entity::Player& player, uint64_t actorId, uint32_t sayId ) override
  {
    const auto seq = quest.getSeq();
    if( actorId == Raimondaux && seq < 8 && steps[ seq ].scene && sayId == steps[ seq ].phrase )
      advance( player, seq, steps[ seq ].scene );
  }

private:
  static constexpr uint32_t Raimondaux = 1005576;
  struct Greeting
  {
    uint8_t phrase;
    uint8_t hint;
    uint8_t scene;
  };

  static constexpr Greeting steps[] =
  {
    {}, {}, { 0, 3, 4 }, { 1, 5, 6 }, {}, { 2, 8, 9 }, {}, { 3, 12, 13 }
  };

  void accept( World::Quest& quest ) override
  {
    quest.setUI8BH( 1 );
    quest.setSeq( Seq1 );
  }

  void onTicket( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == 6 && confirmed( result ) )
      advance( player, 6, 11 );
  }

  void advance( Entity::Player& player, uint8_t seq, uint16_t scene )
  {
    eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR,
      [ seq ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
      {
        if( quest.getSeq() != seq || result.errorCode != Common::EVENT_SCENE_SUCCESS )
          return;

        if( seq == 6 )
          quest.setUI8BH( 0 );
        quest.setSeq( seq == 7 ? SeqFinish : seq + 1 );
      } );
  }
};

EXPOSE_SCRIPT( SubFst122 );
