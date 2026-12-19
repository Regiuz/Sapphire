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
          World::BattleLeve::offerBentbranch( player, [ this ]( Entity::Player& player )
          {
            eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR );
          } );
        } );
    }
    else if( actorId == 1000105 && quest.getSeq() == Seq2 )
      // Scene 7 contains Tierney's trial reminder and the journal instructions.
      eventMgr().playQuestScene( player, getId(), 7, NONE,
        []( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode == Common::EVENT_SCENE_SUCCESS && quest.getSeq() == Seq2 )
            World::BattleLeve::showTrialGuide( player );
        } );
    else if( actorId == 1000105 && quest.getSeq() == SeqFinish )
    {
      if( player.getLeveJournal().hasCompleted( 546 ) )
        return FieldQuest::onTalk( quest, player, actorId );
      // Scene 3 introduces the leve reward. Scene 4 pays the parent quest.
      eventMgr().playQuestScene( player, getId(), 3, HIDE_HOTBAR,
        [ this, actorId ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode == Common::EVENT_SCENE_SUCCESS && quest.getSeq() == SeqFinish )
            World::BattleLeve::redeemBentbranch( player, [ this, actorId ]( Entity::Player& player )
            {
              auto active = player.getQuest( getId() );
              if( active && active->getSeq() == SeqFinish )
                FieldQuest::onTalk( *active, player, actorId );
            } );
        } );
    }
    else
      FieldQuest::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( SubFst070 );
