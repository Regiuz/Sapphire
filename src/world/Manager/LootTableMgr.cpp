#include <iterator>
#include <cctype>
#include <Exd/ExdData.h>
#include <fstream>
#include <filesystem>
#include <iostream>

#include <Common.h>
#include <Service.h>
#include <Logging/Logger.h>

#include <Random/RNGMgr.h>
#include "LootTableMgr.h"

using namespace Sapphire;
using namespace Sapphire::World::Loot;
using namespace Sapphire::World::Manager;
namespace fs = std::filesystem;

namespace
{
  std::string monsterKey( const std::string& name )
  {
    std::string key;
    for( unsigned char c : name )
      if( std::isalnum( c ) )
        key.push_back( static_cast< char >( std::tolower( c ) ) );
    return key;
  }
}// namespace

LootTablePtr LootTableMgr::getMonsterLoot( uint32_t nameId )
{
  auto pName = Common::Service< Data::ExdData >::ref().getRow< Excel::BNpcName >( nameId );
  if( !pName )
    return nullptr;
  const auto it = m_monsterLoot.find( monsterKey( pName->getString( pName->data().Text.SGL ) ) );
  return it == m_monsterLoot.end() ? nullptr : it->second;
}

bool LootTableMgr::cacheLootTables()
{
  m_lootTableMap.clear();
  m_monsterLoot.clear();

  for( auto& p : fs::recursive_directory_iterator( "data/lootTables/" ) )
  {
    if( p.path().extension() == ".json" )
    {
      std::ifstream f( p.path() );
      if( !f )
        return false;

      nlohmann::json j;
      f >> j;

      auto pTable = std::make_shared< LootTable >( j.get< LootTable >() );
      for( const auto& pool : pTable->pools )
      {
        if( !pool.enabled )
          continue;
        uint64_t weight = 0;
        for( const auto& item : pool.items )
        {
          weight += item.weight;
          if( item.quantity.min > item.quantity.max )
            throw std::invalid_argument( p.path().string() + " invalid loot quantity" );
        }
        if( pool.pick.min > pool.pick.max || weight > UINT32_MAX )
          throw std::invalid_argument( p.path().string() + " invalid loot pool" );
      }
      m_lootTableMap.try_emplace( pTable->lootTable, pTable );
      if( pTable->lootTable.rfind( "bnpc_", 0 ) == 0 )
        m_monsterLoot.try_emplace( monsterKey( pTable->lootTable.substr( 5 ) ), pTable );
    }
  }

  return true;
}

std::vector< uint32_t > LootTableMgr::getDungeonGear() const
{
  std::vector< uint32_t > pieces;
  for( const auto& [ name, pTable ] : m_lootTableMap )
    if( name.rfind( "dungeon_", 0 ) == 0 )
      for( const auto& pool : pTable->pools )
        for( const auto& item : pool.items )
          if( item.id )
            pieces.push_back( item.id );
  return pieces;
}

LootTablePtr LootTableMgr::getLootTableByName( const std::string& name )
{
  auto it = m_lootTableMap.find( name );
  if( it == m_lootTableMap.end() )
    return nullptr;
  else
    return it->second;
}

LootTableResult LootTableMgr::rollLoot( const std::string& name )
{
  auto& RNGMgr = Common::Service< Common::Random::RNGMgr >::ref();

  LootTableResult result;

  if( auto pLootTable = getLootTableByName( name ); pLootTable )
  {
    Logger::debug( "LootTableMgr: Rolling for {}", name );
    result.name = pLootTable->lootTable;

    for( const auto& pool : pLootTable->pools )
    {
      if( !pool.enabled )
        continue;

      auto pickCountGen = RNGMgr.getRandGenerator< uint32_t >( pool.pick.min, pool.pick.max );
      uint32_t picks = pickCountGen.next();

      std::vector< LootTableItem > available;
      std::copy_if( pool.items.begin(), pool.items.end(), std::back_inserter( available ),
                    []( const auto& item ) { return item.weight != 0; } );

      for( uint32_t i = 0; i < picks && !available.empty(); ++i )
      {
        const auto item = pickWeightedItem( available );

        auto itemCountGen = RNGMgr.getRandGenerator< uint32_t >( item.quantity.min, item.quantity.max );
        uint32_t qty = itemCountGen.next();

        if( item.id && qty )
          result.items.push_back( { item.id, qty, item.isHq } );

        if( !pool.duplicates )
        {
          available.erase( std::remove_if( available.begin(), available.end(),
                  [ & ]( const auto& x ) { return x.id == item.id; } ),
                  available.end() );
        }
      }
    }

    Logger::debug( "LootTableMgr: Rolled total of {0} item results", result.count() );
  }
    
  return result;
}

const LootTableItem& LootTableMgr::pickWeightedItem( const std::vector< LootTableItem >& items )
{
  auto& RNGMgr = Common::Service< Common::Random::RNGMgr >::ref();
  // calc total weight
  uint32_t totalWeight = 0;
  for( const auto& it : items )
    totalWeight += it.weight;

  // roll for [1, totalWeight]
  auto randGen = RNGMgr.getRandGenerator< uint32_t >( 1, totalWeight );
  uint32_t roll = randGen.next();

  // get item pick
  uint32_t cumulative = 0;
  for( const auto& it : items )
  {
    cumulative += it.weight;
    if( roll <= cumulative )
      return it;
  }

  throw std::runtime_error( "LootTableMgr: pickWeightedItem roll exceeded total weight" );
}
