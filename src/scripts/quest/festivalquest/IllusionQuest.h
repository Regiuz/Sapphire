#pragma once

#include "quest/QuestRoute.h"
#include <Random/RNGMgr.h>
#include <StatusEffect/StatusEffect.h>

namespace Sapphire::ScriptAPI
{
  // All Saints' Wake uses a status parameter to select the disguise in the
  // dialogue. The illusionist can renew it without resetting any objectives.
  class IllusionQuest : public QuestRoute
  {
  public:
    IllusionQuest( uint32_t id, uint32_t illusionist, uint8_t last, std::array< uint16_t, 4 > forms,
                   std::array< uint16_t, 3 > refresh ) :
      QuestRoute( id ),
      m_illusionist( illusionist ),
      m_last( last ),
      m_forms( forms ),
      m_refresh( refresh )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      const auto sequence = quest.getSeq();
      if( sequence < 2 || sequence > m_last )
        return QuestRoute::onTalk( quest, player, actorId );

      if( actorId == m_illusionist )
      {
        eventMgr().playQuestScene( player, getId(), m_refresh[ sequence - 2 ], HIDE_HOTBAR,
          [ this, sequence ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
          {
            if( result.errorCode == Common::EVENT_SCENE_SUCCESS && quest.getSeq() == sequence )
              disguise( player );
          } );
      }
      else if( player.hasStatusEffect( Transfiguration ) )
        QuestRoute::onTalk( quest, player, actorId );
    }

  private:
    void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
    {
      if( quest.getSeq() == 2 )
        disguise( player );
      else if( quest.getSeq() == m_last + 1 )
        player.removeSingleStatusEffectById( Transfiguration );
    }

    void disguise( Entity::Player& player )
    {
      if( player.hasStatusEffect( Transfiguration ) )
        return;

      auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
      const auto index = rng.getRandGenerator< int >( 0, 3 ).next();
      auto pEffect = std::make_shared< StatusEffect::StatusEffect >( Transfiguration, player.getAsPlayer(),
                                                                     player.getAsPlayer(), 600000, 3000 );
      pEffect->setParam( m_forms[ index ] );
      player.addStatusEffect( pEffect );
    }

    static constexpr uint32_t Transfiguration = 565;
    const uint32_t m_illusionist;
    const uint8_t m_last;
    const std::array< uint16_t, 4 > m_forms;
    const std::array< uint16_t, 3 > m_refresh;
  };
}
