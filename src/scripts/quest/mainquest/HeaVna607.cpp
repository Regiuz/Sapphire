#include "../subquest/FieldQuest.h"

using namespace Sapphire;

// Golems Begone
class HeaVna607 : public ScriptAPI::FieldQuest
{
public:
  HeaVna607() : FieldQuest( 67192, 1012097, 1012097, 20 ) {}

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actor ) override
  {
    const auto seq = quest.getSeq();
    if( seq == Seq1 && actor == 1012410 )
    {
      eventMgr().playQuestScene( player, getId(), 6, HIDE_HOTBAR,
        []( World::Quest& current, Entity::Player&, const Event::SceneResult& result ) {
          if( current.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
            current.setSeq( Seq2 );
        } );
      return;
    }

    uint16_t scene = 0;
    if( seq == Seq0 )
      scene = actor == 1012409 ? 2 : actor == 1012410 ? 3 : 0;
    else if( seq == Seq1 )
      scene = actor == 1012409 ? 7 : actor == 1012097 ? 8 : 0;
    else if( seq == Seq2 )
      scene = actor == 1012413 ? 11 : actor == 1014413 ? 13 : actor == 1012411 ? 17 : actor == 1012412 ? 18 : 0;
    else if( seq == SeqFinish )
      scene = actor == 1012409 ? 21 : actor == 1012410 ? 22 : 0;
    if( scene )
      eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR );
    else
      FieldQuest::onTalk( quest, player, actor );
  }

  void onSay( World::Quest& quest, Entity::Player& player, uint64_t actor, uint32_t sayId ) override
  {
    const uint8_t site = actor == 1012413 ? 1 : actor == 1014413 ? 2 : 0;
    if( !site || quest.getSeq() != Seq2 || sayId != site - 1 || quest.getBitFlag8( site ) )
      return;
    eventMgr().playQuestScene( player, getId(), site == 1 ? 12 : 14, HIDE_HOTBAR,
      [ site ]( World::Quest& current, Entity::Player&, const Event::SceneResult& result ) {
        if( result.errorCode != Common::EVENT_SCENE_SUCCESS || current.getSeq() != Seq2 || current.getBitFlag8( site ) )
          return;
        current.setBitFlag8( site, true );
        if( current.getBitFlag8( 1 ) && current.getBitFlag8( 2 ) )
        {
          current.setUI8F( 0 );
          current.setUI8A( 0 );
          current.setSeq( SeqFinish );
        }
        else
          current.setUI8AL( 1 );
      } );
  }
};

EXPOSE_SCRIPT( HeaVna607 );
