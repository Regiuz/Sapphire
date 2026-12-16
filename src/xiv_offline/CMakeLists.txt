# Keep offline sources with the Sapphire components that own their dependencies.
foreach( component IN ITEMS api lobby server world nav_export )
  target_include_directories( ${component} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/.." )
endforeach()

target_sources( api PRIVATE
  OfflineCharacterId.cpp
  OfflineCharacterId.h
  OfflineMode.h
)

target_sources( lobby PRIVATE OfflineEvents.h )
target_sources( server PRIVATE
  OfflineEvents.h
  OfflineSession.cpp
  OfflineSession.h
)

target_sources( world PRIVATE
  CompanionCombat.h
  CompanionGear.cpp
  CompanionGear.h
  CompanionNavigation.cpp
  CompanionNavigation.h
  GroundMesh.h
  OfflineGear.h
  OfflineMode.h
  OfflineParty.cpp
  OfflineParty.h
  OfflineRoster.h
  OfflineRules.h
  tests/FateSmokeTest.cpp
  tests/FateSmokeTest.h
)

target_sources( nav_export PRIVATE GroundMesh.h )
