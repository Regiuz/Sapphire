#pragma once

#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

namespace Sapphire::ScriptAPI
{
  class DutyEntryQuest : public QuestScript
  {
  protected:
    using QuestScript::QuestScript;

    void interactAtSequence( Entity::Player& player, uint8_t sequence, uint32_t action,
                             std::function< void( World::Quest&, Entity::Player& ) > scene )
    {
      auto quest = player.getQuest( getId() );
      if( !quest || quest->getSeq() != sequence )
        return;

      // A timed interaction may outlive its journal slot.
      eventMgr().eventActionStart( player, getId(), action,
        [ sequence, scene ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
        {
          const auto index = player.getQuestIndex( static_cast< uint16_t >( eventId ) );
          if( index < 0 )
            return;
          auto& current = player.getQuestByIndex( index );
          if( current.getSeq() == sequence )
            scene( current, player );
        }, nullptr, 0 );
    }
  };
}// namespace Sapphire::ScriptAPI
