#pragma once

#include <cstdint>

namespace Excel
{
  struct Quest;
}

namespace Sapphire::World
{
  // Scripts can mutate the live journal slot before calling updateQuest.
  // Remember what the client saw independently of the saved quest data.
  class QuestNotices
  {
  public:
    void reset( uint16_t questId = 0, uint8_t sequence = 0 )
    {
      m_questId = questId;
      m_sequence = sequence;
      m_reported = 0;
    }

    void reported( uint16_t questId, uint8_t todo )
    {
      if( questId == m_questId && todo < 24 )
        m_reported |= 1u << todo;
    }

    // Bits identify the client's zero-based QuestTodo rows.
    uint32_t advance( uint16_t questId, uint8_t sequence, const Excel::Quest& sheet );

  private:
    uint16_t m_questId{};
    uint8_t m_sequence{};
    uint32_t m_reported{};
  };
}
