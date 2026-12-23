#pragma once

#include "quest/QuestRoute.h"
#include <Quest/TribalFate.h>

namespace Sapphire::ScriptAPI
{
  class FateDelivery : public QuestRoute
  {
  protected:
    FateDelivery( uint32_t id, uint32_t client ) : QuestRoute( id ), m_delivery( World::TribalFate::delivery( id ) )
    {
      step( 0, Trigger::Talk, client, { prompt( 0 ), dialogue( 1 ) } );
      step( SeqFinish, Trigger::Talk, client, { prompt( 2 ), rewards( 3 ) } )
        .deliver( { { m_delivery.item, 1 } } );
    }

  private:
    void onFateCredited( World::Quest& quest, Entity::Player& player, uint32_t fateId ) override
    {
      if( auto item = m_delivery.proof( quest.getSeq(), fateId ) )
        player.addItem( item );
    }

    const World::TribalFate m_delivery;
  };
}
