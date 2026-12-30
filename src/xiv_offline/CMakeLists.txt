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
  AdventurerTasks.cpp
  AdventurerTasks.h
  CompanionCombat.h
  CompanionGear.cpp
  CompanionGear.h
  CompanionNavigation.cpp
  CompanionNavigation.h
  CompanionReactions.h
  GroundMesh.h
  LivingWorld.cpp
  LivingWorld.h
  Cactpot.cpp
  Cactpot.h
  JumboCactpot.cpp
  JumboCactpot.h
  Frontline.h
  Spiritbond.h
  Workshop.cpp
  Workshop.h
  OfflineGear.h
  OfflineMode.h
  OfflineDuty.cpp
  OfflineDuty.h
  OfflineParty.cpp
  OfflineParty.h
  OfflinePartyInternal.h
  OfflineRoster.h
  OfflineRules.h
  RendererBenchmark.cpp
  RendererBenchmark.h
)

target_sources( nav_export PRIVATE GroundMesh.h )
