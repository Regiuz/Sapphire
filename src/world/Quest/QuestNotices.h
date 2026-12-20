#pragma once

#include <cstdint>

namespace Excel
{
  struct Quest;
}

namespace Sapphire::World
{
  class Quest;

  // Scripts can mutate the live journal slot before calling updateQuest.
  // Remember what the client saw independently of the saved quest data.
  class QuestNotices
  {
  public:
    struct KillProgress
    {
      uint8_t todo{};
      uint8_t count{};
      uint8_t total{};
    };

    void reset( uint16_t questId = 0, uint8_t sequence = 0 )
    {
      m_questId = questId;
      m_sequence = sequence;
      m_reported = 0;
      m_scripted = false;
    }

    void reported( uint16_t questId, uint8_t todo, bool complete )
    {
      if( questId != m_questId || todo >= 24 )
        return;
      m_scripted = true;
      if( complete )
        m_reported |= 1u << todo;
    }

    // Called after the kill script, before publishing the new journal slot.
    KillProgress killProgress( const Quest& before, const Quest& after, uint32_t baseId,
                               uint32_t nameId, uint32_t layoutId ) const;

    // Bits identify the client's zero-based QuestTodo rows.
    uint32_t advance( uint16_t questId, uint8_t sequence, const Excel::Quest& sheet );

  private:
    uint16_t m_questId{};
    uint8_t m_sequence{};
    bool m_scripted{};
    uint32_t m_reported{};
  };
}
