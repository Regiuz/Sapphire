#include "../FieldQuest.h"
#include <Quest/BattleLeve.h>

using namespace Sapphire;

// Leves of Bentbranch. Tierney offers the trial again after a withdrawal.
class SubFst070 : public ScriptAPI::FieldQuest
{
public:
  SubFst070() : FieldQuest( 65756, 1000101, 1000105, 4, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == 1000105 && quest.getSeq() == Seq1 )
    {
      eventMgr().playQuestScene( player, getId(), 1, HIDE_HOTBAR,
        [ this ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 )
            return;
          eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR,
            []( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
            {
              if( result.errorCode == Common::EVENT_SCENE_SUCCESS && quest.getSeq() == Seq1 )
              {
                quest.setSeq( Seq2 );
                World::BattleLeve::showTrialGuide( player );
              }
            } );
        } );
    }
    else if( actorId == 1000105 && quest.getSeq() == Seq2 )
      eventMgr().playQuestScene( player, getId(), 3, NONE,
        []( World::Quest&, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode == Common::EVENT_SCENE_SUCCESS )
            World::BattleLeve::showTrialGuide( player );
        } );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( SubFst070 );
