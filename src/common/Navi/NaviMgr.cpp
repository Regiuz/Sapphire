#include "NaviMgr.h"
#include <Navi/NaviProvider.h>
#include <Service.h>
#include <filesystem>

using namespace Sapphire;

Common::Navi::NaviProviderPtr Common::Navi::NaviMgr::createProvider( const std::string& bgPath ) const
{
  auto provider = std::make_shared< Common::Navi::NaviProvider >( getBgName( bgPath ) );
  return provider->init( m_naviPath ) ? provider : nullptr;
}

bool Common::Navi::NaviMgr::setupTerritory( const std::string& bgPath, uint32_t guid )
{

  // check if a provider exists already
  if( m_naviProviderTerritoryMap.find( guid ) != m_naviProviderTerritoryMap.end() )
    return true;

  if( auto provider = createProvider( bgPath ) )
  {
    m_naviProviderTerritoryMap[ guid ] = provider;
    return true;
  }

  return false;
}

Common::Navi::NaviProviderPtr Common::Navi::NaviMgr::getNaviProvider( const std::string& bgPath, uint32_t guid )
{
  std::string bg = getBgName( bgPath );

  if( m_naviProviderTerritoryMap.find( guid ) != m_naviProviderTerritoryMap.end() )
    return m_naviProviderTerritoryMap[ guid ];

  return nullptr;
}

std::string Common::Navi::NaviMgr::getBgName( const std::string& bgPath ) const
{
  auto findPos = bgPath.find_last_of( '/' );
  if( findPos != std::string::npos )
    return bgPath.substr( findPos + 1 );

  return "";
}
