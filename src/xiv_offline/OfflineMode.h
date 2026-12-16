#pragma once

#include <cstdlib>

namespace Sapphire::Common
{
  inline bool isOfflineSession()
  {
    return std::getenv( "XIV_OFFLINE_SESSION" ) != nullptr;
  }
}// namespace Sapphire::Common
