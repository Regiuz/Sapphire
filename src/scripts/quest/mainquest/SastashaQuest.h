#pragma once

#include "../subquest/FieldQuest.h"
#include <algorithm>
#include <array>
#include <Exd/ExdData.h>
#include <Quest/QuestRequirements.h>

namespace Sapphire::ScriptAPI
{
  // Both versions of It's Probably Pirates end at Baderon. The 3.3 offer
  // adds a conversation with the seasoned adventurer before the Yellowjacket briefing.
  class SastashaQuest : public FieldQuest
  {
  public:
    enum class Route
    {
      Direct,
      ViaAdventurer
    };

    SastashaQuest( uint32_t id, Route route ) :
      FieldQuest( id, Baderon, Baderon, route == Route::ViaAdventurer ? 21 : 18, TurnIn::Talk, Offer::Separate,
                  FADE_OUT | CONDITION_CUTSCENE | HIDE_UI, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ),
      m_briefing( route == Route::ViaAdventurer ? Seq3 : Seq2 )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      const auto seq = quest.getSeq();
      const bool viaAdventurer = m_briefing == Seq3;
      if( seq == Seq0 || seq == SeqFinish )
      {
        if( seq == Seq0 && !canOffer( player ) )
          return;
        FieldQuest::onTalk( quest, player, actorId );
      }
      else if( seq == Seq1 && actorId == VMellpa )
        briefing( player, 2 );
      else if( seq == Seq2 && viaAdventurer && actorId == SeasonedAdventurer )
        briefing( player, 3 );
      else if( seq == Seq2 && viaAdventurer && actorId == VMellpa )
        eventMgr().playQuestScene( player, getId(), 4, HIDE_HOTBAR );
      else if( seq == m_briefing && actorId == Yellowjacket )
        briefing( player, viaAdventurer ? 5 : 3 );
      else if( seq == m_briefing && viaAdventurer && actorId == SeasonedAdventurer )
        eventMgr().playQuestScene( player, getId(), 6, HIDE_HOTBAR );
      else if( seq == m_briefing || seq == m_briefing + 1 )
      {
        // The six adventurers have different dialogue after the briefing.
        const auto it = std::find( Adventurers.begin(), Adventurers.end(), actorId );
        const uint16_t firstScene = viaAdventurer ? 7 : 4;
        const bool unlocked = seq != m_briefing;
        if( it != Adventurers.end() )
          eventMgr().playQuestScene( player, getId(), firstScene + ( unlocked ? 7 : 0 ) + ( it - Adventurers.begin() ), HIDE_HOTBAR );
        else if( actorId == ( unlocked ? Yellowjacket : VMellpa ) )
          eventMgr().playQuestScene( player, getId(), firstScene + ( unlocked ? 13 : 6 ), HIDE_HOTBAR );
      }
    }

  private:
    static constexpr uint32_t Baderon = 1000972;
    static constexpr uint32_t VMellpa = 1003621;
    static constexpr uint32_t SeasonedAdventurer = 1017075;
    static constexpr uint32_t Yellowjacket = 1004472;
    static constexpr std::array< uint32_t, 6 > Adventurers{ 1004473, 1004474, 1004475, 1004476, 1004477, 1004478 };
    const uint8_t m_briefing;

    bool canOffer( Entity::Player& player )
    {
      auto pQuest = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( getId() );
      if( !pQuest || player.isQuestCompleted( getId() ) || player.getLevel() < pQuest->data().ClassLevel )
        return false;

      const auto& data = pQuest->data();
      return World::QuestRequirements::matches( data.PrevQuest, data.PrevQuestOperator, [ & ]( uint32_t id ) {
               return player.isQuestCompleted( id );
             } ) &&
             !World::QuestRequirements::matches( data.ExcludeQuest, data.ExcludeQuestOperator, [ & ]( uint32_t id ) {
               return player.isQuestCompleted( id ) || player.hasQuest( id );
             }, false );
    }

    void briefing( Entity::Player& player, uint16_t scene )
    {
      eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR, bindSceneReturn( &SastashaQuest::onBriefing ) );
    }

    void onBriefing( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      const auto seq = quest.getSeq();
      if( result.errorCode != Common::EVENT_SCENE_SUCCESS || seq < Seq1 || seq > m_briefing )
        return;

      eventMgr().sendEventNotice( player, getId(), seq - 1 );
      // DutyProgress owns the unlock and the transition to the reward scene.
      quest.setSeq( seq + 1 );
    }
  };
}
