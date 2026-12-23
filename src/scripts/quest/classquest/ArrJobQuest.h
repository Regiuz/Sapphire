#pragma once

#include "quest/QuestRoute.h"
#include <Manager/MapMgr.h>
#include <Quest/QuestRequirements.h>

namespace Sapphire::ScriptAPI
{
  // Later job quests require the equipped job, its level and any trial
  // prerequisite even when the client still has an old offer cached.
  class ArrJobQuest : public QuestRoute
  {
  public:
    explicit ArrJobQuest( uint32_t id ) : QuestRoute( id ) {}

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( getId() );
      if( !row || !World::QuestRequirements::meetsClassLevel( row->data(), player ) )
        return;
      if( !quest.getSeq() && !Common::Service< World::Manager::MapMgr >::ref().canAcceptQuest( player, getId(), row->data() ) )
        return;
      QuestRoute::onTalk( quest, player, actorId );
    }
  };
}
