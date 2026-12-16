#pragma once

#ifdef _WIN32
#include <windows.h>
#include <string>
#include <stdexcept>

// Each launcher session creates its own local events. Normal Sapphire runs
// without an event prefix retain the original server lifecycle.
namespace Sapphire::Common
{
  struct OfflineEvents {
    HANDLE wake = nullptr;
    HANDLE ready = nullptr;
    HANDLE stop = nullptr;
    HANDLE active = nullptr;

    OfflineEvents( const OfflineEvents& ) = delete;
    OfflineEvents& operator=( const OfflineEvents& ) = delete;

    bool wakeWorld() const
    {
      if( !wake )
        return true;

      SetEvent( wake );
      HANDLE waits[] = { ready, stop };
      return WaitForMultipleObjects( 2, waits, FALSE, 60000 ) == WAIT_OBJECT_0;
    }

    OfflineEvents()
    {
      wchar_t name[ 128 ]{};
      const auto length = GetEnvironmentVariableW( L"XIV_OFFLINE_SESSION", name, 128 );
      if( !length )
        return;
      if( length >= 128 )
        throw std::runtime_error( "Invalid offline session" );

      auto openEvent = [ & ]( const wchar_t* suffix ) {
        const auto eventName = std::wstring( name ) + suffix;
        HANDLE handle = OpenEventW( SYNCHRONIZE | EVENT_MODIFY_STATE, FALSE, eventName.c_str() );
        if( !handle )
          throw std::runtime_error( "Offline launcher event unavailable" );
        return handle;
      };

      wake = openEvent( L".wake" );
      ready = openEvent( L".ready" );
      stop = openEvent( L".stop" );
      active = openEvent( L".active" );
    }

    ~OfflineEvents()
    {
      for( auto handle : { wake, ready, stop, active } )
      {
        if( handle )
          CloseHandle( handle );
      }
    }
  };
}// namespace Sapphire::Common
#endif
