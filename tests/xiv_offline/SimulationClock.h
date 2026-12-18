#pragma once

#include <Util/TimeSource.h>

namespace Sapphire::World::Tests
{
  class SimulationClock : public Common::Util::TimeSource
  {
  public:
    uint64_t now() const override { return m_tick; }

    class Scope
    {
    public:
      explicit Scope( uint64_t start ) : m_previous( m_tick ) { m_tick = start; }
      ~Scope() { m_tick = m_previous; }
      Scope( const Scope& ) = delete;
      Scope& operator=( const Scope& ) = delete;

      void advance( uint64_t delta ) { m_tick += delta; }

    private:
      uint64_t m_previous;
    };

  private:
    inline static thread_local uint64_t m_tick{};
  };
}
