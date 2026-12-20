#include <stdio.h>
#include <cstdint>
#include <string>
#include <iostream>
#include <chrono>
#include <fstream>
#include <regex>
#include <map>
#include <vector>

#include <queue>
#include <set>
#include <thread>
#include <variant>
#include <Util/Util.h>

#include "exporter.h"
#include "exportmgr.h"

#include "cache.h"
#include "DatCategories/bg/pcb.h"
#include "DatCategories/bg/lgb.h"
#include "DatCategories/bg/sgb.h"

#include <GameData.h>
#include <File.h>
#include <DatCat.h>
#include <ExdData.h>
#include <ExdCat.h>
#include <Exd.h>
#include <DatCategories/DatCommon.h>
#include <DatCategories/InstanceObjectParser.h>
#include <DatCategories/InstanceObject.h>
#include <DatCategories/Layer.h>

using namespace Sapphire;

// garbage to ignore models
bool noObj = false;

std::string gamePath( "D:\\ffxiv3.35\\game\\sqpack" );
std::map< std::string, std::string > exportedTeriMap;

std::set< std::string > zoneDumpList;

std::shared_ptr< Cache > pCache;
std::map< uint32_t, uint16_t > eobjSgbPaths;

xiv::dat::GameData *gameData = nullptr;
xiv::exd::ExdData *eData = nullptr;


enum class TerritoryTypeExdIndexes :
    size_t
{
  TerritoryType = 0,
  Path = 1
};

using namespace std::chrono_literals;

void initExd( const std::string& gamePath )
{
  gameData = gameData ? gameData : new xiv::dat::GameData( gamePath );
  eData = eData ? eData : new xiv::exd::ExdData( *gameData );
  pCache = std::make_shared< Cache >( gameData );
}

void replaceAll( std::string& str, const std::string& from, const std::string& to )
{
  if( from.empty() )
    return;
  size_t start_pos = 0;
  while( ( start_pos = str.find( from, start_pos ) ) != std::string::npos )
  {
    str.replace( start_pos, from.length(), to );
    start_pos += to.length(); // In case 'to' contains 'from', like replacing 'x' with 'yx'
  }
}

std::string getEobjSgbPath( uint32_t eobjId )
{
  static std::map< uint16_t, std::string > exportedSgMap;

  if( !exportedSgMap.empty() )
    return exportedSgMap[ eobjSgbPaths[ eobjId ] ];

  auto& eobjCat = eData->get_category( "EObj" );
  auto& eObjExd = eobjCat.get_data_ln( xiv::exd::Language::en );

  auto& exportedSgCat = eData->get_category( "ExportedSG" );
  auto& exportedSgExd = exportedSgCat.get_data_ln( xiv::exd::Language::none );

  for( auto& row : exportedSgExd.get_rows() )
  {
    auto id = row.first;
    auto& fields = row.second;

    auto path = std::get< std::string >( fields.at( 0 ) );
    exportedSgMap[ id ] = path;
  }

  uint16_t exportedSgId{ 0 };

  for( auto& row : eObjExd.get_rows() )
  {
    auto id = row.first;
    auto& fields = row.second;

    eobjSgbPaths[ id ] = std::get< uint16_t >( fields.at( 11 ) );
  }
  return exportedSgMap[ exportedSgId ];
}

std::string zoneNameToPath( const std::string& name )
{
  std::string path;
  bool found = false;

  auto& cat = eData->get_category( "TerritoryType" );
  auto& exd = cat.get_data_ln( xiv::exd::Language::none );
  for( auto& row : exd.get_rows() )
  {
    auto& fields = row.second;
    auto teriName = std::get< std::string >(
      fields.at( static_cast< size_t >( TerritoryTypeExdIndexes::TerritoryType ) ) );
    if( teriName.empty() )
      continue;
    auto teriPath = std::get< std::string >( fields.at( static_cast< size_t >( TerritoryTypeExdIndexes::Path ) ) );
    if( !found && ( Common::Util::toLowerCopy( name ) == Common::Util::toLowerCopy( teriName ) ) )
    {
      path = teriPath;
      found = true;
    }
  }

  if( found )
  {
    //path = path.substr( path.find_first_of( "/" ) + 1, path.size() - path.find_first_of( "/" ));
    //path = std::string( "ffxiv/" ) + path;
    path = std::string( "bg/" ) + path.substr( 0, path.find( "/level/" ) );
    //printf( "[Info] Found path for %s\n", name.c_str() );
  }
  else
  {
    throw std::runtime_error( "Unable to find path for " + name +
                              ".\n\tPlease double check spelling." );
  }

  return path;
}

static void transformVertex( vec3& v, const vec3& scale, const vec3& rotation, const vec3& translation )
{
  v.x *= scale.x;
  v.y *= scale.y;
  v.z *= scale.z;
  v = v * matrix4::rotateX( rotation.x );
  v = v * matrix4::rotateY( rotation.y );
  v = v * matrix4::rotateZ( rotation.z );
  v.x += translation.x;
  v.y += translation.y;
  v.z += translation.z;
}

// Copperbell's grates use model collision boxes without separate PCB files.
// Include the complete box so upright panels remain walls after rotation.
static void exportGrate( const BGEntry& part, ExportedGroup& group )
{
  if( part.header.CollisionType != COLLISION_ATTRIBUTE_TYPE_Box || !part.header.CollisionConfig ||
      part.collisionConfig.CollisionBoxShape != TriggerBoxShapeBox )
    return;
  if( part.modelFileName != "bg/ffxiv/wil_w1/dun/w1d1/bgparts/w1d1_a2_mesh1.mdl" &&
      part.modelFileName != "bg/ffxiv/wil_w1/dun/w1d1/bgparts/w1d1_a2_mesh2.mdl" )
    return;

  const auto& box = part.collisionConfig;
  const auto& local = box.CollisionBoxTransformation;
  const auto& world = part.header.Transformation;
  ExportedModel model;
  model.name = part.modelFileName + "_" + std::to_string( part.header.InstanceID );
  model.meshes.emplace_back();
  auto& mesh = model.meshes.back();
  for( unsigned i = 0; i < 8; ++i )
  {
    vec3 v( ( i & 1 ) ? box.AABBMaxX : box.AABBMinX,
            ( i & 2 ) ? box.AABBMaxY : box.AABBMinY,
            ( i & 4 ) ? box.AABBMaxZ : box.AABBMinZ );
    transformVertex( v, local.Scale, local.Rotation, local.Translation );
    transformVertex( v, world.Scale, world.Rotation, world.Translation );
    mesh.verts.insert( mesh.verts.end(), { v.x, v.y, v.z } );
  }
  mesh.indices = {
    2, 6, 7, 2, 7, 3,  0, 1, 5, 0, 5, 4,
    0, 4, 6, 0, 6, 2,  1, 3, 7, 1, 7, 5,
    0, 2, 3, 0, 3, 1,  4, 5, 7, 4, 7, 6
  };
  group.models.emplace( model.name, std::move( model ) );
}

int totalModels = 0;

void buildModelEntry( std::shared_ptr< PCB_FILE > pPcbFile, ExportedGroup& exportedGroup,
                      const std::string& name, const std::string& groupName,
                      const vec3 *scale = nullptr,
                      const vec3 *rotation = nullptr,
                      const vec3 *translation = nullptr,
                      const InstanceObject *pSgbEntry = nullptr )
{
  auto& pcb_file = *pPcbFile.get();

  ExportedModel model;
  model.name = name + "_" + std::to_string( totalModels++ );
  model.meshes.resize( pcb_file.entries.size() );

  uint32_t meshCount = 0;
  for( const auto& entry : pcb_file.entries )
  {
    ExportedMesh mesh;

    mesh.verts.resize( ( entry.header.num_vertices + entry.header.num_v16 ) * 3 );
    mesh.indices.resize( entry.header.num_indices * 3 );

    float x_base = abs( float( entry.header.x1 - entry.header.x ) );
    float y_base = abs( float( entry.header.y1 - entry.header.y ) );
    float z_base = abs( float( entry.header.z1 - entry.header.z ) );

    auto makeTranslation = [ & ]( vec3& v )
    {
      if( pSgbEntry )
      {
        const auto& t = pSgbEntry->Transformation;
        transformVertex( v, t.Scale, t.Rotation, t.Translation );
      }
      if( scale )
        transformVertex( v, *scale, *rotation, *translation );
    };
    int verts = 0;
    int indices = 0;

    for( auto& vertex : entry.data.vertices )
    {
      vec3 v( vertex.x, vertex.y, vertex.z );
      makeTranslation( v );

      mesh.verts[ verts++ ] = v.x;
      mesh.verts[ verts++ ] = v.y;
      mesh.verts[ verts++ ] = v.z;
    }

    for( const auto& link : entry.data.vertices_i16 )
    {
      vec3 v( float( link.x ) / 0xFFFF, float( link.y ) / 0xFFFF, float( link.z ) / 0xFFFF );

      v.x = v.x * x_base + entry.header.x;
      v.y = v.y * y_base + entry.header.y;
      v.z = v.z * z_base + entry.header.z;

      makeTranslation( v );

      mesh.verts[ verts++ ] = v.x;
      mesh.verts[ verts++ ] = v.y;
      mesh.verts[ verts++ ] = v.z;
    }

    for( const auto& index : entry.data.indices )
    {
      mesh.indices[ indices++ ] = index.index[ 0 ];
      mesh.indices[ indices++ ] = index.index[ 1 ];
      mesh.indices[ indices++ ] = index.index[ 2 ];
      // std::cout << std::to_string( index.unknown[0] )<< " " << std::to_string( index.unknown[1] )<< " " << std::to_string( index.unknown[2]) << std::endl;
    }
    model.meshes[ meshCount++ ] = mesh;
  }
  exportedGroup.models[ model.name ] = model;
}

bool pcbTransformModel( const std::string& fileName, const vec3 *scale, const vec3 *rotation,
                        const vec3 *translation, ExportedGroup& exportgroup, const InstanceObject *pModel = nullptr )
{
  if( auto pPcbFile = pCache->getPcbFile( fileName ) )
  {
    buildModelEntry( pPcbFile, exportgroup, fileName, exportgroup.name, scale, rotation, translation, pModel );
  }
  return true;
};

void exportSgbModel( const std::string& sgbFilePath, InstanceObjectEntry *pSg, ExportedGroup& exportgroup,
                     bool isEobj = false )
{
  if( auto pSgbFile = pCache->getSgbFile( sgbFilePath ) )
  {
    auto& sgbFile = *pSgbFile;

    for( const auto& layer : sgbFile.layers )
    {
      auto& layerInstances = sgbFile.layerInstanceObjects[ layer.LayerID ];
      for( const auto& instance : layerInstances )
      {
        switch( instance->getType() )
        {
          case BG:
          {
            auto model = dynamic_cast< BGEntry * >( instance.get() );
            std::string collisionFile = model->collisionFileName;
            pcbTransformModel( collisionFile, &pSg->header.Transformation.Scale,
                               &pSg->header.Transformation.Rotation,
                               &pSg->header.Transformation.Translation,
                               exportgroup, &instance->header );
            break;
          }


          case SharedGroup:
          {
            auto sharedGroup = dynamic_cast< SharedGroupEntry * >( instance.get() );
            if( sharedGroup->header.NotCreateNavimeshDoor )
            {
              std::cout << "Skipping for NotCreateNavimeshDoor -> " << sharedGroup->AssetPath << "\n";
              continue;
            }
            auto newinstance = *instance;

            auto& translate = newinstance.header.Transformation.Translation;

            newinstance.header.Transformation.Scale.x *= pSg->header.Transformation.Scale.x;
            newinstance.header.Transformation.Scale.y *= pSg->header.Transformation.Scale.y;
            newinstance.header.Transformation.Scale.z *= pSg->header.Transformation.Scale.z;

            translate = translate * matrix4::rotateX( pSg->header.Transformation.Rotation.x );
            translate = translate * matrix4::rotateY( pSg->header.Transformation.Rotation.y );
            translate = translate * matrix4::rotateZ( pSg->header.Transformation.Rotation.z );

            newinstance.header.Transformation.Translation.x += pSg->header.Transformation.Translation.x;
            newinstance.header.Transformation.Translation.y += pSg->header.Transformation.Translation.y;
            newinstance.header.Transformation.Translation.z += pSg->header.Transformation.Translation.z;


            exportSgbModel( sharedGroup->AssetPath, &newinstance, exportgroup );
            break;
          }
          default:
            break;
        }

      }
    }
  }
};


std::string getTerrainPath( const std::string& path )
{
  const auto data = pCache->getFileBuffer( path + ".lvb" );
  if( data.size() < sizeof( SGB_HEADER ) + sizeof( Scene_t ) )
    return {};
  Scene_t scene{};
  std::memcpy( &scene, &data[ sizeof( SGB_HEADER ) ], sizeof( scene ) );
  const auto settingsOffset = sizeof( SGB_HEADER ) + scene.Settings;
  if( scene.Settings <= 0 || settingsOffset + sizeof( SceneSettings_t ) > data.size() )
    return {};
  SceneSettings_t settings{};
  std::memcpy( &settings, &data[ settingsOffset ], sizeof( settings ) );
  const auto offset = settingsOffset + settings.TerrainAssetPath;
  if( settings.TerrainAssetPath <= 0 || offset >= data.size() )
    return {};
  const auto start = data.begin() + offset;
  return std::string( start, std::find( start, data.end(), '\0' ) );
}

int main( int argc, char* argv[] )
{
  printf( "Usage: nav_export \"path/to/game/sqpack\" <jobs> [--list | --ground | --verify | --visibility zone ... | zone ...]\n"
          "- Omit zones to generate all maps. Use --list to print territory IDs, names and map paths.\n" );

  auto startTime = std::chrono::high_resolution_clock::now();
  auto entryStartTime = std::chrono::high_resolution_clock::now();

  bool generateNavmesh = true;
  int nJobs = std::thread::hardware_concurrency();

  int exportFileType = 0;
  if( !noObj )
    exportFileType |= ExportFileType::WavefrontObj;
  if( generateNavmesh )
    exportFileType |= ExportFileType::Navmesh;

  if( argc > 1 )
    gamePath = std::string( argv[ 1 ] );

  if( argc > 2 )
    nJobs = std::max( 1, std::atoi( argv[ 2 ] ) );

  if( argc == 4 && std::string( argv[ 3 ] ) == "--ground" )
  {
    // Upgrade existing exports without rebuilding Detour tiles.
    int failures = 0;
    for( const auto& entry : fs::directory_iterator( "navi" ) )
    {
      const auto name = entry.path().filename().string();
      const auto obj = entry.path() / ( name + ".obj" );
      if( !fs::exists( obj ) || !fs::exists( entry.path() / ( name + ".nav" ) ) )
        continue;
      TiledNavmeshGenerator gen;
      if( !gen.init( fs::absolute( obj ).string(), 1 ) || !gen.saveGround( name ) || !gen.saveGround( name, true ) )
      {
        std::cerr << "Failed to generate ground for " << name << std::endl;
        ++failures;
      }
    }
    return failures ? 1 : 0;
  }

  try
  {
    initExd( gamePath );
    getEobjSgbPath( 0 );
  } catch( std::exception& e )
  {
    printf( "Unable to initialise EXD!\n" );
    return -1;
  }

  auto& territories = eData->get_category( "TerritoryType" ).get_data_ln( xiv::exd::Language::none );
  const bool list = argc == 4 && std::string( argv[ 3 ] ) == "--list";
  const bool verify = argc == 4 && std::string( argv[ 3 ] ) == "--verify";
  if( list || verify )
  {
    std::set< std::string > maps;
    size_t available = 0;
    size_t verified = 0;
    for( const auto& [ id, fields ] : territories.get_rows() )
    {
      const auto& name = std::get< std::string >( fields.at( static_cast< size_t >( TerritoryTypeExdIndexes::TerritoryType ) ) );
      const auto& path = std::get< std::string >( fields.at( static_cast< size_t >( TerritoryTypeExdIndexes::Path ) ) );
      if( path.empty() )
        continue;
      const auto present = !pCache->getFileBuffer( "bg/" + path + ".lvb" ).empty();
      if( list )
        std::cout << id << '\t' << name << '\t' << path << '\t' << ( present ? "available" : "missing" ) << '\n';
      if( !present )
        continue;
      ++available;
      const auto map = path.substr( path.find_last_of( '/' ) + 1 );
      if( verify && maps.insert( map ).second )
      {
        if( NavmeshExporter::verify( fs::path( "navi" ) / map ) )
          ++verified;
        else
          std::cerr << "Missing or invalid navigation data for " << map << std::endl;
      }
    }
    if( verify )
      std::cout << "Verified " << verified << " of " << maps.size() << " maps for " << available
                << " available territories." << std::endl;
    delete eData;
    delete gameData;
    return list || ( verified && verified == maps.size() ) ? 0 : 1;
  }

  ExportMgr exportMgr( nJobs );
  const bool visibilityOnly = argc > 3 && std::string( argv[ 3 ] ) == "--visibility";
  if( visibilityOnly && argc < 5 )
    return 1;
  int failures = 0;
  if( argc > 3 )
  {
    for( int i = visibilityOnly ? 4 : 3; i < argc; ++i )
      zoneDumpList.emplace( argv[ i ] );
  }
  else
  {
    for( const auto& [ id, fields ] : territories.get_rows() )
    {
      const auto& name = std::get< std::string >( fields.at( static_cast< size_t >( TerritoryTypeExdIndexes::TerritoryType ) ) );
      if( !name.empty() )
        zoneDumpList.emplace( name );
    }
  }

  for( auto& zoneName : zoneDumpList )
  {
    try
    {
      entryStartTime = std::chrono::high_resolution_clock::now();

      const auto& zonePath = zoneNameToPath( zoneName );
      if( zonePath.empty() )
        throw std::runtime_error( "Unknown zone " + zoneName );
      if( exportedTeriMap.find( zonePath ) != exportedTeriMap.end() )
        continue;

      std::unordered_map< uint32_t, SharedGroupEntry* > m_sharedGroupMap;
      std::unordered_map< uint32_t, EventObjectEntry* > m_eventObjectMap;

      std::string zoneNameShort = zonePath.substr( zonePath.find_last_of( '/' ) + 1 );

      ExportedZone exportedZone;
      exportedZone.name = zoneNameShort;
      exportedTeriMap[ zonePath ] = zoneNameShort;

      // Some event maps share terrain with another level.
      auto terrain = getTerrainPath( zonePath + "/level/" + zoneNameShort );
      if( terrain.empty() )
        terrain = zonePath;
      const auto collisionFilePath = terrain + "/collision/";
      const auto listPcbPath = collisionFilePath + "list.pcb";
      std::string bgLgbPath( zonePath + "/level/bg.lgb" );
      std::string planmapLgbPath( zonePath + "/level/planmap.lgb" );
      // Indoor maps may have only placed objects, and terrain can exist without a plan layer.
      std::vector< std::shared_ptr< LGB_FILE > > lgbList;
      for( const auto& path : { bgLgbPath, planmapLgbPath } )
      {
        if( auto pLayer = pCache->getLgbFile( path ) )
          lgbList.push_back( pLayer );
      }

      std::vector< std::string > stringList;
      const auto data = pCache->getFileBuffer( listPcbPath );
      for( size_t offset = 0x20; offset + sizeof( uint16_t ) <= data.size(); offset += 0x20 )
      {
        uint16_t id = 0;
        std::memcpy( &id, &data[ offset ], sizeof( id ) );
        char fileName[ 16 ];
        std::snprintf( fileName, sizeof( fileName ), "tr%04u.pcb", static_cast< unsigned >( id ) );
        stringList.push_back( collisionFilePath + fileName );
      }

      ExportedGroup exportedTerrainGroup;
      exportedTerrainGroup.name = zoneName + "_terrain";
      for( const auto& fileName : stringList )
      {
        if( auto pPcbFile = pCache->getPcbFile( fileName ) )
          buildModelEntry( pPcbFile, exportedTerrainGroup, fileName, zoneNameShort );
      }
      exportedZone.groups.emplace( exportedTerrainGroup.name, exportedTerrainGroup );

      for( const auto& lgb : lgbList )
      {
        for( const auto& group : lgb->groups )
        {
          ExportedGroup exportedGroup;
          exportedGroup.name = group.name;
          //std::cout << "\t" << group.name << " Size " << group.header.InstanceObject_Count << "\n";
          for( const auto& pEntry : group.entries )
          {
            std::string fileName( "" );
            fileName.resize( 256 );

            // write files
            switch( pEntry->getType() )
            {
              case eAssetType::NaviMeshRange:
              {
              //  std::cout << "NaviMeshRange\n";
              }
              break;

              case eAssetType::MapRange:
              {
                auto mapRange = static_cast< MapRangeEntry * >( pEntry.get() );
                vec3 rangePos = mapRange->header.Transformation.Translation;
                exportedZone.mapRanges.push_back( rangePos );
              }
              break;

              case eAssetType::DoorRange:
              {
              //  std::cout << "DoorRange\n";
              }
              break;

              case eAssetType::CollisionBox:
              {
              //  std::cout << "CollisionBox\n";
              }
              break;

              case eAssetType::BG:
              {
                auto pBgParts = static_cast< BGEntry * >( pEntry.get() );
                fileName = pBgParts->collisionFileName;
                if( pBgParts->collisionFileName.empty() )
                {
                  exportGrate( *pBgParts, exportedGroup );
                  continue;
                }
                pcbTransformModel( fileName,
                                   &pBgParts->header.Transformation.Scale,
                                   &pBgParts->header.Transformation.Rotation,
                                   &pBgParts->header.Transformation.Translation, exportedGroup );
              }
              break;

              // gimmick entry
              case eAssetType::SharedGroup:
              {
                auto pSg = static_cast< SharedGroupEntry * >( pEntry.get() );

                m_sharedGroupMap[ pEntry->header.InstanceID ] = pSg;

                exportSgbModel( pSg->AssetPath, pSg, exportedGroup );
              }
              break;

              case eAssetType::EventObject:
              {
                auto pEobj = static_cast< EventObjectEntry * >( pEntry.get() );

                m_eventObjectMap[ pEntry->header.InstanceID ] = pEobj;

                pcbTransformModel( fileName, &pEntry->header.Transformation.Scale,
                                   &pEntry->header.Transformation.Rotation,
                                   &pEntry->header.Transformation.Translation, exportedGroup );

                auto sgbPath = getEobjSgbPath( pEobj->header.BaseId );
                if( !sgbPath.empty() )
                {
                  exportSgbModel( sgbPath, pEobj, exportedGroup, true );
                }
              }
              break;
              default:
              {
              //  std::cout << "Asset Type:" << pEntry->getType() << "\n";
              }
              break;
            }
          }
          exportedZone.groups.emplace( group.name, exportedGroup );
        }
      }

      pCache->purge();


      // gather dynamic collisions controlled by eobj
      for( auto [ id, object] : m_eventObjectMap )
      {
        if( object->header.BoundInstanceID != 0 )
        {
          auto pBoundGroup = m_sharedGroupMap[ object->header.BoundInstanceID ];
          if( !pBoundGroup )
            continue;

          std::cout << "Found BoundInstanceID " << object->header.BoundInstanceID << " to " << object->header.BaseId <<"\n";
          std::cout << "\t " << pBoundGroup->AssetPath << "\n";

          if( auto pSgbFile = pCache->getSgbFile( pBoundGroup->AssetPath ) )
          {
            int memberIdx = 0;

            for( auto& [layerId, layers]: pSgbFile->layerInstanceObjects )
            {
              for( auto& instanceObject : layers )
              {
                if( instanceObject->getType() == CollisionBox )
                {
                  auto collisionBox = static_cast< CollisionBoxEntry * >( instanceObject.get() );
                  const char* shapeStr = "Unknown";
                  switch( collisionBox->header.triggerBoxShape )
                  {
                    case TriggerBoxShapeBox: shapeStr = "Box"; break;
                    case TriggerBoxShapeSphere: shapeStr = "Sphere"; break;
                    case TriggerBoxShapeCylinder: shapeStr = "Cylinder"; break;
                    case TriggerBoxShapeBoard: shapeStr = "Board"; break;
                    case TriggerBoxShapeMesh: shapeStr = "Mesh"; break;
                    case TriggerBoxShapeBoardBothSides: shapeStr = "Board Both Sides"; break;
                    default: shapeStr = "Unknown"; break;
                  }
                  std::cout << "\t\t " << "- " << instanceObject->header.InstanceID  << " CollisionBox Shape:" << shapeStr << "\n";
                }
              }

            }

            if( !pSgbFile->timelines.empty() )
              std::cout << "\t\tTimelines: " << "\n";
            for( auto&timeline : pSgbFile->timelines )
            {


              std::cout << "\t\t-- " << timeline.MemberID << " - " << pSgbFile->timelineNames[ memberIdx ] << "\n";
              const char* collisionStateStr = "Unknown";
              switch( timeline.CollisionState )
              {
                case eTimelineCollisionState::NoChange: collisionStateStr = "No Change"; break;
                case eTimelineCollisionState::On: collisionStateStr = "On"; break;
                case eTimelineCollisionState::Off: collisionStateStr = "Off"; break;
              }
              std::cout << "\t\t\t-- CollisionState:" << collisionStateStr << "\n";
              ++memberIdx;
            }

          }

        }

      }


      bool hasGeometry = false;
      for( const auto& [ name, group ] : exportedZone.groups )
      {
        if( !group.models.empty() )
          hasGeometry = true;
      }
      if( !hasGeometry )
      {
        ++failures;
        std::cout << "No collision geometry for " << zoneNameShort << std::endl;
        continue;
      }

      if( visibilityOnly )
      {
        exportMgr.exportZone( exportedZone, ExportFileType::WavefrontObj );
        const auto obj = fs::absolute( fs::path( "navi" ) / zoneNameShort / ( zoneNameShort + ".obj" ) );
        TiledNavmeshGenerator gen;
        if( !gen.init( obj.string(), nJobs ) || !gen.saveGround( zoneNameShort, true ) )
          throw std::runtime_error( "Unable to write visibility mesh for " + zoneNameShort );
      }
      else
        exportMgr.exportZone( exportedZone, static_cast< ExportFileType >( exportFileType ) );

      printf( "Export completed for %s in %lld seconds \n",
              zoneName.c_str(),
              std::chrono::duration_cast< std::chrono::seconds >(
                std::chrono::high_resolution_clock::now() - entryStartTime ).count() );
    } catch( std::exception& e )
    {
      ++failures;
      printf( "%s", ( std::string( e.what() ) + "\n" ).c_str() );
      printf( "Unable to extract collision data for %s.\n", zoneName.c_str() );
    }
  }
  pCache->purge();

  std::cout << "\n\n\n";

  printf( "Finished all tasks in %lld seconds\n",
          std::chrono::duration_cast< std::chrono::seconds >( std::chrono::high_resolution_clock::now() - startTime ).
          count() );

  delete eData;
  delete gameData;

  return failures ? 1 : 0;
}
