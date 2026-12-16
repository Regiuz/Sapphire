#pragma once

#include "OfflineEvents.h"

namespace Sapphire::World
{
  class WorldServer;

  class OfflineSession
  {
  public:
    void start();
    bool waitForTick( WorldServer& server );

  private:
#ifdef _WIN32
    Common::OfflineEvents m_events;
    bool m_active = false;
#endif
  };
}// namespace Sapphire::World
