#pragma once

#include "quest/QuestRoute.h"
#include <Quest/QuestRequirements.h>

namespace Sapphire::ScriptAPI
{
  class JobUnlockQuest : public QuestRoute
  {
  public:
    explicit JobUnlockQuest( uint32_t id ) : QuestRoute( id ) {}

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( getId() );
      if( row && World::QuestRequirements::meetsClassLevel( row->data(), player ) )
        QuestRoute::onTalk( quest, player, actorId );
    }

  protected:
    // The client presents the stone in the scene after QuestReward.
    // QuestRoute keeps the selected reward until this scene returns.
    static Scene jobStone( uint16_t scene )
    {
      return dialogue( scene, FADE_OUT | HIDE_UI );
    }

    void completed( Entity::Player& player ) override
    {
      player.addGearSet();
    }
  };
}
