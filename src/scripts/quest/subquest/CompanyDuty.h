#pragma once

#include "FieldQuest.h"
#include <Exd/ExdData.h>
#include <Network/Util/PacketUtil.h>
#include <Quest/QuestRequirements.h>

namespace Sapphire::ScriptAPI
{
  // Shadows Uncast and Gilding the Bilious use the same flow in all three companies.
  class CompanyDuty : public FieldQuest
  {
  public:
    CompanyDuty( uint32_t id, uint32_t commander, uint32_t contact ) :
      FieldQuest( id, commander, commander, 3 ), m_contact( contact ) {}

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( getId() );
      if( !row || player.isQuestCompleted( getId() ) )
        return;
      const auto& data = row->data();
      const auto gc = player.getGc();
      if( !gc || gc > player.getGcRankArray().size() || gc != data.GrandCompany ||
          player.getGcRankArray()[ gc - 1 ] < data.GrandCompanyRank ||
          !World::QuestRequirements::meetsClassLevel( data, player ) ||
          !World::QuestRequirements::matches( data.PrevQuest, data.PrevQuestOperator, [&]( uint32_t id ) {
            return player.isQuestCompleted( id );
          } ) )
      {
        Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage,
          "You do not meet the level, rank or quest requirements for this mission." );
        return;
      }

      if( quest.getSeq() == Seq1 && actorId == m_contact )
        eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR, bindSceneReturn( &CompanyDuty::onBriefing ) );
      else
        FieldQuest::onTalk( quest, player, actorId );
    }

  private:
    void onBriefing( World::Quest& quest, Entity::Player&, const Event::SceneResult& result )
    {
      // DutyProgress unlocks the dungeon at sequence 2 and credits a subsequent clear.
      if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
        quest.setSeq( Seq2 );
    }

    const uint32_t m_contact;
  };
}
