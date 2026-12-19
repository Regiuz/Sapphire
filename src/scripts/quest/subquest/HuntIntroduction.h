#pragma once

#include "FieldQuest.h"
#include <Exd/ExdData.h>
#include <Network/Util/PacketUtil.h>
#include <Quest/QuestRequirements.h>

namespace Sapphire::ScriptAPI
{
  class HuntIntroduction : public FieldQuest
  {
  public:
    HuntIntroduction( uint32_t id, uint32_t giver, uint32_t officer ) :
      FieldQuest( id, giver, officer, 2 ), m_giver( giver ) {}

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( getId() );
      if( !row || player.isQuestCompleted( getId() ) )
        return;
      const auto& data = row->data();
      auto company = player.getGc();
      if( !company || company > player.getGcRankArray().size() || company != data.GrandCompany ||
          player.getGcRankArray()[ company - 1 ] < data.GrandCompanyRank ||
          !World::QuestRequirements::meetsClassLevel( data, player ) )
      {
        Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage,
          "Let the Hunt Begin requires a level 50 combat class and the rank of second lieutenant in this Grand Company." );
        return;
      }
      if( quest.getSeq() == SeqFinish && actorId == m_giver )
        eventMgr().playQuestScene( player, getId(), 3, HIDE_HOTBAR );
      else
        FieldQuest::onTalk( quest, player, actorId );
    }

  private:
    void accept( World::Quest& quest ) override { quest.setSeq( SeqFinish ); }
    const uint32_t m_giver;
  };
}
