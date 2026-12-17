#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // The event item must be used on the same living enemy that earns kill credit.
  class MarkedHuntQuest : public FieldQuest
  {
  public:
    MarkedHuntQuest( uint32_t id, uint32_t giver, uint32_t base, uint32_t name, TurnIn turnIn ) :
      FieldQuest( id, giver, giver, turnIn == TurnIn::Trade ? 3 : 2, turnIn ),
      m_base( base ),
      m_name( name ),
      m_collect( turnIn == TurnIn::Trade )
    {
    }

    void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto pEvent = player.getEvent( getId() );
      auto pZone = teriMgr().getTerritoryByGuId( player.getTerritoryId() );
      if( quest.getSeq() != Seq1 || !pEvent || !pZone )
        return;

      auto pEnemy = pZone->getActiveBNpcByEntityId( static_cast< uint32_t >( pEvent->getActorId() ) );
      if( !pEnemy || !pEnemy->isAlive() || pEnemy->getBNpcBaseId() != m_base || pEnemy->getBNpcNameId() != m_name )
        return;

      // A and B hold the client objective and inventory counts.
      const auto target = pEnemy->getId();
      quest.setUI8C( static_cast< uint8_t >( target ) );
      quest.setUI8D( static_cast< uint8_t >( target >> 8 ) );
      quest.setUI8E( static_cast< uint8_t >( target >> 16 ) );
      quest.setUI8F( static_cast< uint8_t >( target >> 24 ) );
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || bnpc.getBNpcBaseId() != m_base || bnpc.getBNpcNameId() != m_name )
        return;

      const uint32_t target = quest.getUI8C() | ( quest.getUI8D() << 8 ) | ( quest.getUI8E() << 16 ) |
                              ( static_cast< uint32_t >( quest.getUI8F() ) << 24 );
      if( !target || target != bnpc.getId() )
        return;

      quest.setUI8C( 0 );
      quest.setUI8D( 0 );
      quest.setUI8E( 0 );
      quest.setUI8F( 0 );
      quest.setUI8AL( 1 );
      quest.setUI8BH( m_collect ? 1 : 0 );
      quest.setUI8BL( 0 );
      quest.setSeq( SeqFinish );
    }

  private:
    void accept( World::Quest& quest ) override
    {
      if( m_collect )
        quest.setUI8BL( 1 );
      else
        quest.setUI8BH( 1 );
      quest.setSeq( Seq1 );
    }

    const uint32_t m_base;
    const uint32_t m_name;
    const bool m_collect;
  };
}
