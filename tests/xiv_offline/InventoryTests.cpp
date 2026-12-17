#include "TestSuites.h"

#include <Actor/Player.h>
#include <Database/DatabaseDef.h>
#include <Exd/ExdData.h>
#include <Inventory/Item.h>
#include <Logging/Logger.h>
#include <Manager/ItemMgr.h>
#include <Service.h>

using namespace Sapphire;
using namespace Sapphire::Common;

namespace Sapphire::World::Tests
{
  namespace
  {
    bool checkAwards( Entity::Player& player )
    {
      auto& exd = Service< Data::ExdData >::ref();
      for( uint32_t id = 2; id <= 19; ++id )
      {
        const auto slot = static_cast< uint16_t >( id - 2 );
        const auto type = static_cast< CrystalType >( id - 1 );
        auto pStack = player.addItem( id, 3 );
        if( !pStack || pStack->getCategory() != ItemUICategory::Crystal ||
            player.getItemAt( Crystal, slot ) != pStack || player.getCrystal( type ) != 3 )
        {
          Logger::error( "Crystal item {} was not placed in slot {}", id, slot );
          return false;
        }

        player.addCrystal( type, 2 );
        if( player.getCrystal( type ) != 5 || player.addItem( id, pStack->getMaxStackSize() ) ||
            !player.removeItem( id, 4 ) || player.getCrystal( type ) != 1 || player.removeItem( id, 2 ) )
          return false;
      }

      struct Equipment
      {
        EquipSlotCategory category;
        InventoryType container;
      };

      const Equipment slots[] = {
        { CharaMainHand, ArmoryMain }, { MainTwoHandedWeapon, ArmoryMain }, { CharaOffHand, ArmoryOff },
        { CharaHead, ArmoryHead }, { CharaBody, ArmoryBody }, { CharaHands, ArmoryHand },
        { CharaWaist, ArmoryWaist }, { CharaLegs, ArmoryLegs }, { CharaFeet, ArmoryFeet },
        { CharaEars, ArmoryEar }, { CharaNeck, ArmoryNeck }, { CharaWrist, ArmoryWrist },
        { CharaRing, ArmoryRing }, { CharaSoulCrystal, ArmorySoulCrystal }
      };

      uint32_t weapon = 0;
      for( const auto& slot : slots )
      {
        uint32_t id = 0;
        for( uint32_t i = 1; i < 10000; ++i )
        {
          auto pRow = exd.getRow< Excel::Item >( i );
          if( pRow && pRow->data().Slot == slot.category && pRow->data().EquipLevel )
          {
            id = i;
            break;
          }
        }

        const auto freeSlot = player.getFreeContainerSlot( slot.container );
        auto pItem = id ? player.addItem( id ) : nullptr;
        if( !pItem || !Manager::ItemMgr::isArmory( slot.container ) ||
            player.getItemAt( slot.container, freeSlot.second ) != pItem )
        {
          Logger::error( "Equipment category {} failed for item {}", static_cast< uint8_t >( slot.category ), id );
          return false;
        }
        if( slot.category == CharaMainHand )
          weapon = id;
      }

      if( player.getFreeSlotsInBags() != 100 )
        return false;

      auto pPotion = player.addItem( 4551 );
      if( !pPotion || player.getItemAt( Bag0, 0 ) != pPotion )
        return false;

      player.setConfigFlags( HideHead );
      auto pWeapon = player.addItem( weapon );
      if( !pWeapon || player.getItemAt( Bag0, 1 ) != pWeapon )
        return false;

      player.setConfigFlags( StoreNewItemsInArmouryChest );
      while( player.getFreeContainerSlot( ArmoryMain ).second >= 0 )
      {
        if( !player.addItem( weapon ) || player.getItemAt( Bag0, 2 ) )
          return false;
      }

      auto pOverflow = player.addItem( weapon );
      return pOverflow && player.getItemAt( Bag0, 2 ) == pOverflow;
    }

    bool checkLegacyCrystals( Entity::Player& player )
    {
      auto& db = Service< Db::DbWorkerPool< Db::ZoneDbConnection > >::ref();
      const auto fire = player.getItemAt( Crystal, 6 )->getUId();
      const auto ice = player.getItemAt( Crystal, 7 )->getUId();
      auto pOther = player.createItem( 2, 5 );
      if( !pOther )
        return false;

      // Two icons for one Fire Crystal stack, a separate Ice Crystal stack,
      // and a different Fire Shard stack whose destination is already occupied.
      db.directExecute( fmt::format( "UPDATE charaglobalitem SET stack = IF(itemId = {}, 126, 165) "
                                     "WHERE CharacterId = 0 AND itemId IN ({}, {})", fire, fire, ice ) );
      db.directExecute( "UPDATE charaiteminventory SET container_6 = 0, container_7 = 0 "
                        "WHERE CharacterId = 0 AND storageId = 2001" );
      db.directExecute( fmt::format( "UPDATE charaiteminventory SET container_3 = {}, container_4 = {}, "
                                     "container_5 = {}, container_6 = {} WHERE CharacterId = 0 AND storageId = 0",
                                     fire, fire, ice, pOther->getUId() ) );
      for( int login = 0; login < 2; ++login )
      {
        auto pLoaded = Entity::make_Player();
        pLoaded->initInventory();
        auto pBagStack = pLoaded->getItemAt( Bag0, 6 );
        if( pLoaded->getCrystal( FireCrystal ) != 126 || pLoaded->getCrystal( IceCrystal ) != 165 ||
            pLoaded->getItemAt( Crystal, 6 )->getUId() != fire || pLoaded->getItemAt( Crystal, 7 )->getUId() != ice ||
            pLoaded->getItemAt( Bag0, 3 ) || pLoaded->getItemAt( Bag0, 4 ) || pLoaded->getItemAt( Bag0, 5 ) ||
            !pBagStack || pBagStack->getUId() != pOther->getUId() || pBagStack->getStackSize() != 5 ||
            pLoaded->getCrystal( FireShard ) != 1 || !pLoaded->getItemAt( Bag0, 2 ) )
          return false;
      }

      auto rows = db.query( "SELECT container_3, container_4, container_5 FROM charaiteminventory "
                            "WHERE CharacterId = 0 AND storageId = 0" );
      return rows && rows->next() && !rows->getUInt64( 1 ) && !rows->getUInt64( 2 ) && !rows->getUInt64( 3 );
    }
  }// namespace

  bool testInventory()
  {
    auto pPlayer = Entity::make_Player();

    // Reserve the unassigned character ID for this fixture only when it is unused.
    auto& db = Service< Db::DbWorkerPool< Db::ZoneDbConnection > >::ref();
    auto pRows = db.query( "SELECT (SELECT COUNT(*) FROM charaglobalitem WHERE CharacterId = 0) + "
                           "(SELECT COUNT(*) FROM charaiteminventory WHERE CharacterId = 0)" );
    if( pPlayer->getCharacterId() || !pRows || !pRows->next() || pRows->getUInt( 1 ) )
      return false;

    pRows.reset();

    db.directExecute( "INSERT INTO charaiteminventory (CharacterId, storageId) VALUES (0, 0), (0, 2001), (0, 3500)" );
    pPlayer->initInventory();
    bool passed = checkAwards( *pPlayer );
    if( passed )
    {
      auto pLoaded = Entity::make_Player();
      pLoaded->initInventory();
      for( const auto type : { FireShard, WaterCrystal, WaterCluster } )
      {
        if( pLoaded->getCrystal( type ) != 1 )
          passed = false;
      }
      if( !pLoaded->getItemAt( Bag0, 2 ) || !pLoaded->getItemAt( ArmoryMain, 24 ) )
        passed = false;
      if( !passed )
        Logger::error( "Inventory reload failed" );
    }

    if( passed )
    {
      passed = checkLegacyCrystals( *pPlayer );
      if( !passed )
        Logger::error( "Legacy crystal inventory recovery failed" );
    }

    db.directExecute( "DELETE FROM charaiteminventory WHERE CharacterId = 0 AND storageId IN (0, 2001, 3500)" );
    db.directExecute( "DELETE FROM charaglobalitem WHERE CharacterId = 0" );
    if( passed )
      Logger::info( "Crystal stacks, legacy bag recovery, armoury categories, opt-out, overflow and inventory reload passed" );
    return passed;
  }
}// namespace Sapphire::World::Tests
