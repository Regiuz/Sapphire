#pragma once

#include <array>
#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Hunts use the first three objective counters. A collected item occupies
  // the second counter so it can also be presented in the trade scene.
  class HuntQuest : public FieldQuest
  {
  public:
    struct Enemy
    {
      uint32_t base;
      uint32_t name{ 0 };
    };

    HuntQuest( uint32_t id, uint32_t giver, std::array< Enemy, 3 > enemies, uint8_t required,
               TurnIn turnIn = TurnIn::Talk, Offer offer = Offer::Separate ) :
      FieldQuest( id, giver, giver, offer == Offer::Combined ? 1 : turnIn == TurnIn::Trade ? 3 : 2, turnIn, offer ),
      m_enemies( enemies ),
      m_required( required ),
      m_collect( turnIn == TurnIn::Trade )
    {
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || !bnpc.getBNpcBaseId() )
        return;

      std::array< uint8_t, 3 > counts{ quest.getUI8AL(), quest.getUI8BH(), quest.getUI8BL() };
      for( uint8_t i = 0; i < m_enemies.size(); ++i )
      {
        const auto& enemy = m_enemies[ i ];
        if( bnpc.getBNpcBaseId() != enemy.base || ( enemy.name && bnpc.getBNpcNameId() != enemy.name ) ||
            counts[ i ] >= m_required )
          continue;

        ++counts[ i ];
        quest.setUI8AL( counts[ 0 ] );
        quest.setUI8BH( m_collect ? counts[ 0 ] : counts[ 1 ] );
        quest.setUI8BL( counts[ 2 ] );
        eventMgr().sendEventNotice( player, getId(), i, 2, counts[ i ], m_required );
        for( size_t j = 0; j < m_enemies.size(); ++j )
        {
          if( m_enemies[ j ].base && counts[ j ] < m_required )
            return;
        }
        quest.setSeq( SeqFinish );
        return;
      }
    }

  private:
    const std::array< Enemy, 3 > m_enemies;
    const uint8_t m_required;
    const bool m_collect;
  };
}
