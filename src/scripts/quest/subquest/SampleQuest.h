#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Event item actions targeting live battle NPCs use the entity id on the event.
  class SampleQuest : public FieldQuest
  {
  public:
    SampleQuest( uint32_t id, uint32_t giver, uint32_t recipient, uint32_t enemy, uint8_t required ) :
      FieldQuest( id, giver, recipient, 3, TurnIn::Trade ),
      m_enemy( enemy ),
      m_required( required )
    {
    }

    void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto pEvent = player.getEvent( getId() );
      auto pZone = teriMgr().getTerritoryByGuId( player.getTerritoryId() );
      if( quest.getSeq() != Seq1 || !pEvent || !pZone )
        return;

      auto pEnemy = pZone->getActiveBNpcByEntityId( static_cast< uint32_t >( pEvent->getActorId() ) );
      if( !pEnemy || !pEnemy->isAlive() || pEnemy->getBNpcBaseId() != m_enemy )
        return;

      // Weaken the target first. Capture removes it without awarding kill loot.
      if( !pEnemy->getMaxHp() || pEnemy->getHpPercent() > 50 || !pEnemy->hateListHasActor( player.getAsPlayer() ) )
        return;

      pEnemy->hateListClear();
      pEnemy->setHp( 0 );
      pZone->removeActor( pEnemy );

      const auto count = static_cast< uint8_t >( quest.getUI8BL() + 1 );
      quest.setUI8BL( count );
      eventMgr().sendEventNotice( player, getId(), 0, 2, count, m_required );
      if( count >= m_required )
      {
        quest.setUI8BH( 0 );
        quest.setSeq( SeqFinish );
      }
    }

  private:
    void accept( World::Quest& quest ) override
    {
      quest.setUI8BH( 1 );
      quest.setSeq( Seq1 );
    }

    const uint32_t m_enemy;
    const uint8_t m_required;
  };
}
