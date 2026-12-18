#pragma once

#include <cstdint>

namespace Sapphire::Common::Util
{
  // Register before the first clock read. Returning zero delegates to wall time.
  class TimeSource
  {
  public:
    virtual ~TimeSource() = default;
    virtual uint64_t now() const = 0;
  };
}
