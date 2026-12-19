#include "TestSuites.h"

#include <Actor/Player.h>
#include <Action/AdditionalActions.h>
#include <Database/DatabaseDef.h>
#include <Exd/ExdData.h>
#include <Inventory/Item.h>
#include <Logging/Logger.h>
#include <Manager/ActionMgr.h>
#include <Manager/QuestMgr.h>
#include <Manager/ItemMgr.h>
#include <Manager/TaskMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Network/PacketWrappers/UpdateInventorySlotPacket.h>
#include <StatusEffect/StatusEffect.h>
#include <Territory/Territory.h>
#include <Service.h>
#include <xiv_offline/Workshop.h>
#include <Util/Util.h>

using namespace Sapphire;
using namespace Sapphire::Common;

namespace Sapphire::World::Tests
{
  namespace
  {
    bool checkConsumables( Entity::Player& player )
    {
      auto pZone = Service< Manager::TerritoryMgr >::ref().getTerritoryByTypeId( 148 );
      if( !pZone )
        return false;

      player.setId( 0x10000003 );
      player.setTerritoryId( pZone->getGuId() );
      player.setTerritoryTypeId( pZone->getTerritoryTypeId() );
      player.setLookAt( CharaLook::Race, 1 );
      player.setLookAt( CharaLook::Tribe, 1 );
      player.setClassJob( ClassJob::Lancer );
      player.setLevel( 50 );
      equipAdventurer( player, { 1821 } );
      const auto use = [ & ]( uint32_t key, uint16_t slot = UINT16_MAX, uint16_t bag = UINT16_MAX ) {
        Service< Manager::ActionMgr >::ref().handleItemAction( player, key, slot, bag, 31 );
        auto& tasks = Service< Manager::TaskMgr >::ref();
        const auto now = Util::getTimeMs();
        tasks.update( now );
        tasks.update( now + 301 );
      };

      const auto job = static_cast< uint32_t >( player.getClass() );
      const auto strengthBefore = player.getStatValue( BaseParam::Strength );
      if( player.allocateAttribute( job + 1, 0, 1 ) || player.allocateAttribute( job, 6, 1 ) ||
          player.allocateAttribute( job, 0, UINT32_MAX ) || !player.allocateAttribute( job, 0, 25 ) ||
          !player.allocateAttribute( job, 0, 5 ) || player.allocateAttribute( job, 2, 1 ) ||
          player.getStatValue( BaseParam::Strength ) != strengthBefore + 30 || player.getPhysicalBonus()[ 0 ] != 30 )
        return false;
      player.setHp( 1 );
      if( !player.addItem( 5881 ) )
        return false;
      use( 5881 );
      if( player.getPhysicalBonus()[ 0 ] || player.getStatValue( BaseParam::Strength ) != strengthBefore ||
          !player.getSlotsOfItemsInInventory( 5881 ).empty() || player.resetAttributes() )
        return false;
      player.resetRecastGroups();
      Logger::info( "Class point budget, stat refresh and reset item passed" );

      const auto [ bag, slot ] = player.getFreeBagSlot();
      auto pNormal = player.addItem( 4551, 1, false, true, false );
      auto pHigh = player.addItem( 4551, 2, true );
      auto pEther = player.addItem( 4555 );
      if( !pNormal || player.getItemAt( bag, slot ) != pNormal || !pHigh || !pEther || player.getMaxHp() < 625 )
        return false;

      player.setHp( 1 );
      player.setMp( 0 );
      use( 1004551, slot, bag );
      use( 4555, slot, bag );
      if( player.getHp() != 1 || player.getMp() || player.getRecastGroup( 58 ) || pHigh->getStackSize() != 2 )
        return false;

      use( 1004551 );
      auto pSaved = Service< Manager::ItemMgr >::ref().loadItem( pHigh->getUId() );
      if( player.getHp() != 201 || !pSaved || !pSaved->isHq() || pSaved->getStackSize() != 1 ||
          player.getRecastGroupsMax()[ 58 ] != 22.5f || player.getItemAt( bag, slot ) != pNormal )
      {
        Logger::error( "HQ potion recovery, source stack or cooldown failed, HP {}", player.getHp() );
        return false;
      }
      use( 4555 );
      use( 4551, slot, bag );
      if( player.getHp() != 201 || player.getMp() || player.getItemAt( bag, slot ) != pNormal )
        return false;

      player.resetRecastGroups();
      use( 4551, slot, bag );
      if( player.getHp() != 361 || player.getRecastGroupsMax()[ 58 ] != 25.f || player.getItemAt( bag, slot ) )
        return false;

      player.resetRecastGroups();
      use( 4555 );
      if( player.getMp() != std::min( player.getMaxMp() * 28 / 100, 90u ) || player.getHp() != 361 )
        return false;

      player.resetRecastGroups();
      player.setLevel( 10 );
      player.calculateStats();
      player.setHp( 1 );
      player.setMp( 0 );
      if( !player.addItem( 4559 ) )
        return false;
      use( 4559 );
      if( player.getHp() != 1 + player.getMaxHp() * 28 / 100 || player.getMp() != player.getMaxMp() * 24 / 100 )
        return false;

      player.resetRecastGroups();
      player.setHp( player.getMaxHp() - 1 );
      use( 1004551 );
      if( player.getHp() != player.getMaxHp() || Service< Manager::ItemMgr >::ref().loadItem( pHigh->getUId() ) )
        return false;

      const auto vit = player.getStatValue( BaseParam::Vitality );
      if( !player.addItem( 4639, 2 ) )
        return false;
      use( 4639 );
      auto pMeal = player.getStatusEffectById( 48 );
      if( !pMeal || pMeal->getParam() != 146 || pMeal->getDuration() != 1800000 ||
          player.getStatValue( BaseParam::Vitality ) != vit + 1 )
      {
        Logger::error( "Marmot Steak param {}, duration {}, vitality {} -> {}", pMeal ? pMeal->getParam() : 0,
                       pMeal ? pMeal->getDuration() : 0, vit, player.getStatValue( BaseParam::Vitality ) );
        return false;
      }
      use( 4639 );
      pMeal = player.getStatusEffectById( 48 );
      if( !pMeal || pMeal->getDuration() < 3590000 || player.getStatValue( BaseParam::Vitality ) != vit + 1 )
        return false;
      player.removeSingleStatusEffectById( 48 );
      if( player.getStatValue( BaseParam::Vitality ) != vit )
        return false;

      const auto strength = player.getStatValue( BaseParam::Strength );
      player.resetRecastGroups();
      if( !player.addItem( 4594, 1, true ) )
        return false;
      use( 1004594 );
      if( !player.hasStatusEffect( 49 ) || player.getStatValue( BaseParam::Strength ) !=
          strength + std::min( strength * 20 / 100, 15u ) )
        return false;
      player.removeSingleStatusEffectById( 49 );
      if( player.getStatValue( BaseParam::Strength ) != strength )
        return false;
      Logger::info( "Potion quality, recovery caps, recasts, ether, elixir, meals and medicine passed" );
      return true;
    }

    bool checkAdditionalActions()
    {
      using namespace Action::AdditionalActions;
      auto pPlayer = Entity::make_Player();
      auto& player = *pPlayer;
      player.setClassJob( ClassJob::Pugilist );
      player.setLevel( 11 );
      player.setClassJob( ClassJob::Lancer );
      player.setLevel( 50 );
      if( update( player, 0, 0, 59 ) || canUse( player, 90 ) )
        return false;

      player.updateQuestsCompleted( 65591 );
      player.setClassJob( ClassJob::Pugilist );
      player.setLevel( 50 );
      player.setClassJob( ClassJob::Lancer );
      if( !canUse( player, 90 ) || canUse( player, 59 ) || update( player, 0, 0, 90 ) ||
          !update( player, 0, 0, 59 ) || !update( player, 0, 9, 65 ) || update( player, 0, 1, 59 ) ||
          update( player, 1, 256, 1 ) || update( player, 1, 0, 10 ) || update( player, 2, 0, 1 ) ||
          !update( player, 1, 0, 9 ) || !canUse( player, 59 ) || player.getBorrowAction()[ 0 ] != 65 ||
          player.getBorrowAction()[ 9 ] != 59 )
        return false;

      player.setLevelSync( 10 );
      if( canUse( player, 90 ) || canUse( player, 59 ) )
        return false;
      player.setLevelSync( 0 );
      player.setClassJob( ClassJob::Dragoon );
      if( !canUse( player, 90 ) || canUse( player, 59 ) || update( player, 1, 0, 5 ) )
        return false;
      player.setClassJob( ClassJob::Lancer );

      auto& db = Service< Db::DbWorkerPool< Db::ZoneDbConnection > >::ref();
      const auto index = Service< Data::ExdData >::ref().getRow< Excel::ClassJob >(
        static_cast< uint8_t >( player.getClass() ) )->data().WorkIndex;
      const auto where = " WHERE CharacterId = 0 AND ClassIdx = " + std::to_string( index );
      auto rows = db.query( "SELECT COUNT(*) FROM characlass" + where );
      if( player.getCharacterId() || !rows || !rows->next() || rows->getUInt( 1 ) )
        return false;

      rows.reset();
      player.insertDbClass( index, player.getLevel() );
      const auto saved = player.getBorrowAction();
      player.getBorrowAction().fill( 0 );
      const bool loaded = player.loadClassData();
      db.directExecute( "DELETE FROM characlass" + where );
      return loaded && player.getBorrowAction() == saved && update( player, 0, 9, 0 ) && !canUse( player, 59 );
    }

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

      auto& quests = Service< Manager::QuestMgr >::ref();
      std::map< uint32_t, uint32_t > items;
      if( !quests.prepareQuestRewards( player, static_cast< uint16_t >( 65665 ), 0, items ) ||
          items[ 5 ] != 23 || items.count( 6 ) )
        return false;

      // A direct unlock with the same numeric ID as Jump must not grant Jump.
      const auto jump = static_cast< UnlockEntry >( 46 );
      player.updateQuestsCompleted( 66967 );
      if( !player.hasReward( UnlockEntry::ChallengeLog ) || player.hasReward( jump ) )
        return false;
      player.updateQuestsCompleted( static_cast< uint16_t >( 66603 ) );
      if( !player.hasReward( jump ) || player.hasReward( UnlockEntry::AdvancedMateriaMelding ) )
        return false;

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
      if( !pOverflow || player.getItemAt( Bag0, 2 ) != pOverflow ||
          !player.canReceiveItems( { { weapon, 97 }, { 4551, 1 } } ) ||
          player.canReceiveItems( { { weapon, 98 } } ) || player.canReceiveItems( { { 2, 10000 } } ) )
        return false;

      pOverflow->materia[ 4 ] = { 7, 3 };
      pOverflow->setDurability( 23100 );
      player.writeItem( pOverflow );
      auto pSaved = Service< Manager::ItemMgr >::ref().loadItem( pOverflow->getUId() );
      return pSaved && pSaved->materia[ 4 ].type == 7 && pSaved->materia[ 4 ].grade == 3 &&
             pSaved->getDurability() == 23100;
    }

    bool checkWorkshop( Entity::Player& player )
    {
      auto& exd = Service< Data::ExdData >::ref();
      player.setLoadingComplete( true );
      player.setHp( 100 );
      player.setLookAt( CharaLook::Tribe, 1 );
      player.setTerritoryTypeId( 148 );
      player.setPos( { 65.052f, 9.925f, -237.792f }, false );
      auto equip = [ & ]( ClassJob job ) {
        player.setClassJob( job );
        player.setLevel( 5 );
        for( uint32_t id = 1; id < 6000; ++id )
        {
          auto pData = exd.getRow< Excel::Item >( id );
          if( pData && pData->data().Class == static_cast< uint8_t >( job ) &&
              pData->data().EquipLevel == 1 && Manager::ItemMgr::getCharaEquipSlotCategoryToArmoryId( pData->data().Slot ) == ArmoryMain )
          {
            auto pItem = player.createItem( id, 1 );
            if( !pItem )
              return false;
            pItem->setDurability( 30000 );
            Logger::info( "Testing tool {} on class {}", id, static_cast< uint8_t >( job ) );
            player.updateContainer( GearSet0, MainHand, pItem );
            return true;
          }
        }
        return false;
      };
      if( !equip( ClassJob::Miner ) )
        return false;
      player.setTerritoryTypeId( 140 );
      player.setPos( { 254.751f, 61.861f, 204.8f }, false );
      if( !Workshop::handleCommand( player, "!gather 5106" ) || !player.removeItem( 5106 ) )
        return false;
      Workshop::logout( player );
      player.setTerritoryTypeId( 134 );
      player.setPos( { -294.712f, 33.137f, -579.434f }, false );
      Workshop::handleCommand( player, "!gather 5599" );
      if( !player.getSlotsOfItemsInInventory( 5599 ).empty() )
        return false;
      player.setLevel( 20 );
      if( !Workshop::handleCommand( player, "!gather 5599" ) || !player.removeItem( 5599 ) )
        return false;
      Workshop::logout( player );
      player.setTerritoryTypeId( 148 );
      player.setPos( { 65.052f, 9.925f, -237.792f }, false );
      if( !equip( ClassJob::Botanist ) || !Workshop::handleCommand( player, "!gather 5380" ) ||
          player.getSlotsOfItemsInInventory( 5380 ).empty() )
        return false;
      Logger::info( "Testing gathering recast" );
      Workshop::handleCommand( player, "!gather 5380" );
      Workshop::logout( player );
      if( !equip( ClassJob::Carpenter ) || !Workshop::handleCommand( player, "!craft 1008" ) ||
          !player.getSlotsOfItemsInInventory( 5361 ).empty() || !player.addItem( 5380, 2 ) )
        return false;
      Logger::info( "Testing recipe with sufficient stock" );
      Workshop::startCraft( player, 1, 1008, 2 );
      Workshop::startCraft( player, 4, 1008, 0 );
      if( !player.getSlotsOfItemsInInventory( 5361 ).empty() )
        return false;
      Workshop::startCraft( player, 0, 1008, 0 );
      if( player.getCrystal( WindShard ) || !player.addItem( 5380, 6 ) )
        return false;
      player.addCrystal( WindShard, 2 );
      player.setLevel( 10 );
      const auto now = Common::Util::getTimeMs();
      Workshop::update( player, now + 5000 );
      // A repeated request during a single synthesis recast must not queue a batch.
      Workshop::startCraft( player, 1, 1008, 2 );
      Workshop::update( player, now + 6000 );
      if( player.getCrystal( WindShard ) != 2 )
        return false;
      Workshop::startCraft( player, 1, 1008, 2, now + 7000 );
      Workshop::update( player, now + 9999 );
      if( player.getCrystal( WindShard ) != 2 )
        return false;
      Workshop::update( player, now + 10000 );
      Workshop::cancelCraft( player );
      Workshop::update( player, now + 15000 );
      if( player.getCrystal( WindShard ) != 1 )
        return false;
      Workshop::startCraft( player, 1, 1008, 1, now + 16000 );
      Workshop::update( player, now + 19000 );
      Workshop::logout( player );
      Logger::info( "Quick synthesis recast, partial cancellation and completion passed" );
      Logger::info( "After synthesis: logs {} lumber {} shards {}",
                    player.getSlotsOfItemsInInventory( 5380 ).size(), player.getSlotsOfItemsInInventory( 5361 ).size(),
                    player.getCrystal( WindShard ) );
      player.setGrandCompany( 2 );
      player.addCurrency( CurrencyType::SerpentSeal, 2200 );
      Workshop::handleCommand( player, "!company issuance" );
      Workshop::handleCommand( player, "!company issuance" );
      if( player.getCurrency( CurrencyType::SerpentSeal ) != 2000 || !player.removeItem( 6018 ) )
        return false;
      Workshop::handleCommand( player, "!company promote" );
      Workshop::handleCommand( player, "!company promote" );
      if( player.getGcRankArray()[ 1 ] != 2 || player.getCurrency( CurrencyType::SerpentSeal ) )
        return false;
      Logger::info( "Company issuance, duplicate purchase and seal promotion checks passed" );
      return player.getSlotsOfItemsInInventory( 5380 ).empty() &&
             !player.getSlotsOfItemsInInventory( 5361 ).empty() && !player.getCrystal( WindShard );
    }

    bool checkEquipment( Entity::Player& player )
    {
      // Hard leather skullcap, a level 15 crafted piece with two sockets.
      auto pPiece = player.createItem( 2672, 1 );
      if( !pPiece || !player.addItem( 5604 ) )
        return false;
      pPiece->setDurability( 0 );
      player.updateContainer( GearSet0, Head, pPiece );
      player.addCurrency( CurrencyType::Gil, 5000 );
      Workshop::handleCommand( player, "!repair" );
      Logger::info( "Quoted repair with {} gil and {} condition", player.getCurrency( CurrencyType::Gil ), pPiece->getDurability() );
      if( pPiece->getDurability() || player.getCurrency( CurrencyType::Gil ) != 5000 )
        return false;
      Workshop::handleCommand( player, "!repair all" );
      Logger::info( "After repair {} gil and {} condition", player.getCurrency( CurrencyType::Gil ), pPiece->getDurability() );
      if( pPiece->getDurability() != 30000 || player.getCurrency( CurrencyType::Gil ) != 4970 )
        return false;
      pPiece->setDurability( 15000 );
      Workshop::repairEquipment( player, false, GearSet0, Head, 2672 );
      if( pPiece->getDurability() != 15000 || !player.addItem( 5595 ) )
        return false;
      player.setClassJob( ClassJob::Leatherworker );
      player.setLevel( 5 );
      Workshop::repairEquipment( player, true, GearSet0, Head, 2673 );
      if( pPiece->getDurability() != 15000 )
        return false;
      Workshop::repairEquipment( player, true, GearSet0, Head, 2672 );
      if( pPiece->getDurability() != 45000 || !player.getSlotsOfItemsInInventory( 5595 ).empty() ||
          player.getCurrency( CurrencyType::Gil ) != 4970 )
        return false;
      auto& quest = player.getQuestByIndex( 0 );
      quest = Quest( static_cast< uint16_t >( 66176 ), 1, 0 );
      auto pZone = Service< Manager::TerritoryMgr >::ref().getTerritoryByTypeId( 141 );
      if( !pZone )
        return false;
      player.setTerritoryId( pZone->getGuId() );
      player.setTerritoryTypeId( 141 );
      player.setPos( { 115.156f, 31.9002f, -392.182f }, false );
      const auto command = "!meld " + std::to_string( Head ) + " 5604";
      Workshop::handleCommand( player, "!meld " + std::to_string( Head ) + " 0" );
      Workshop::handleCommand( player, command );
      player.updateQuestsCompleted( 66175 );
      Workshop::handleCommand( player, command );
      player.setLevel( 20 );
      Workshop::handleCommand( player, command );
      if( quest.getUI8AL() || player.getSlotsOfItemsInInventory( 5604 ).empty() ||
          !player.addItem( 5599, 8 ) || !player.addItem( 5600 ) )
        return false;
      Workshop::handleCommand( player, command );
      if( quest.getUI8AL() != 1 || quest.getSeq() != 1 )
        return false;
      auto pReloaded = Service< Manager::ItemMgr >::ref().loadItem( pPiece->getUId() );
      Logger::info( "Meld type {} loaded as {} on item level {}", pPiece->materia.front().type,
                    pReloaded ? pReloaded->materia.front().type : 0, pPiece->getItemLevel() );
      if( !pReloaded || pReloaded->getDurability() != 45000 || pReloaded->materia.front().type != 2 ||
          !player.getSlotsOfItemsInInventory( 5604 ).empty() )
        return false;
      player.setPos( { 140.f, 31.9002f, -392.182f }, false );
      if( !player.addItem( 5604 ) )
        return false;
      Workshop::handleCommand( player, command );
      if( quest.getUI8AL() != 1 || !player.getSlotsOfItemsInInventory( 5604 ).empty() )
        return false;
      player.setPos( { 115.156f, 31.9002f, -392.182f }, false );
      for( uint8_t count = 2; count <= 8; ++count )
      {
        if( count % 2 == 0 )
          player.updateContainer( GearSet0, Head, player.createItem( 2672, 1 ) );
        if( !player.addItem( 5604 ) )
          return false;
        Workshop::handleCommand( player, command );
        if( quest.getUI8AL() != count || quest.getSeq() != ( count == 8 ? 255 : 1 ) )
          return false;
      }
      if( !player.getSlotsOfItemsInInventory( 5599 ).empty() || !player.getSlotsOfItemsInInventory( 5600 ).empty() )
        return false;
      player.updateQuestsCompleted( 66176 );
      if( !player.hasReward( UnlockEntry::AdvancedMateriaMelding ) )
        return false;
      Logger::info( "Repair, catalyst consumption, reload and eight local melds passed" );
      return true;
    }

    bool checkAccessoryTabs( Entity::Player& player )
    {
      // Check the 3.3 NormalItem storage IDs independently of the server enum.
      constexpr uint16_t ears = 3207, neck = 3208, wrists = 3209, rings = 3300;
      auto gorget = player.addItem( 4309 );
      auto earrings = player.addItem( 4205 );
      auto wristlets = player.addItem( 4094 );
      auto ring = player.addItem( 4422, 1, true );
      if( !gorget || !earrings || !wristlets || !ring ||
          player.getItemAt( neck, 1 ) != gorget || player.getItemAt( ears, 1 ) != earrings ||
          player.getItemAt( wrists, 1 ) != wristlets || player.getItemAt( rings, 1 ) != ring )
        return false;

      player.moveItem( rings, 1, ears, 3 );
      if( player.swapItem( wrists, 1, rings, 1 ).second >= 0 || player.getItemAt( rings, 1 ) != ring ||
          player.getItemAt( wrists, 1 ) != wristlets || player.getItemAt( ears, 3 ) )
        return false;

      // Keep the correct items from checkAwards in slot zero, reverse the new
      // pair and leave one more HQ gorget with no matching earring to swap.
      auto extra = player.createItem( 4309, 1, true );
      if( !extra )
        return false;
      auto& db = Service< Db::DbWorkerPool< Db::ZoneDbConnection > >::ref();
      db.directExecute( fmt::format( "UPDATE charaiteminventory SET container_1 = {}, container_2 = {} "
                                     "WHERE CharacterId = 0 AND storageId = 3207", gorget->getUId(), extra->getUId() ) );
      db.directExecute( fmt::format( "UPDATE charaiteminventory SET container_1 = {} "
                                     "WHERE CharacterId = 0 AND storageId = 3208", earrings->getUId() ) );
      db.directExecute( fmt::format( "UPDATE charaiteminventory SET container_1 = {} "
                                     "WHERE CharacterId = 0 AND storageId = 3209", ring->getUId() ) );
      db.directExecute( fmt::format( "UPDATE charaiteminventory SET container_1 = {} "
                                     "WHERE CharacterId = 0 AND storageId = 3300", wristlets->getUId() ) );
      for( int login = 0; login < 2; ++login )
      {
        auto loaded = Entity::make_Player();
        loaded->initInventory();
        const auto matches = [ & ]( uint16_t tab, uint16_t slot, const ItemPtr& expected ) {
          auto item = loaded->getItemAt( tab, slot );
          return item && expected && item->getUId() == expected->getUId() && item->isHq() == expected->isHq();
        };
        if( !matches( ears, 0, player.getItemAt( ears, 0 ) ) || !matches( neck, 0, player.getItemAt( neck, 0 ) ) ||
            !matches( ears, 1, earrings ) || loaded->getItemAt( ears, 2 ) ||
            !matches( neck, 1, gorget ) || !matches( neck, 2, extra ) ||
            !matches( wrists, 1, wristlets ) || !matches( rings, 1, ring ) )
        {
          Logger::error( "Unexpected saved accessory slots after login {}", login + 1 );
          return false;
        }
      }
      return true;
    }

    bool checkRingSwaps()
    {
      using Network::Packets::WorldPackets::Server::makeSlotUpdate;
      auto player = Entity::make_Player();
      player->initInventory();
      player->setId( 0x10000003 );
      player->setLookAt( CharaLook::Race, 1 );
      player->setLookAt( CharaLook::Tribe, 1 );
      player->setClassJob( ClassJob::Lancer );
      player->setLevel( 30 );
      auto copper = player->getItemAt( 3300, 1 );
      auto gridanian = player->addItem( 4428 );
      if( !copper || !gridanian || player->getItemAt( 3300, 2 ) != gridanian )
        return false;
      player->moveItem( 3300, 1, GearSet0, Ring1 );
      player->moveItem( 3300, 2, GearSet0, Ring2 );
      if( player->getItemAt( GearSet0, Ring1 ) != copper || player->getItemAt( GearSet0, Ring2 ) != gridanian )
        return false;

      player->setConfigFlags( HideHead );
      const auto [ bag, slot ] = player->getFreeBagSlot();
      auto brass = player->addItem( 4430 );
      if( !brass || player->getItemAt( bag, slot ) != brass )
        return false;
      const auto [ tab, index ] = player->swapItem( bag, slot, GearSet0, Ring2 );
      if( tab != 3300 || index != 1 || player->getItemAt( tab, index ) != gridanian ||
          player->getItemAt( GearSet0, Ring1 ) != copper || player->getItemAt( GearSet0, Ring2 ) != brass )
        return false;
      const auto returned = makeSlotUpdate( *player, tab, index, 42 );
      if( returned->data().item.storageId != 3300 || returned->data().item.catalogId != 4428 ||
          makeSlotUpdate( *player, bag, slot, 42 )->data().item.catalogId != 0 )
        return false;

      player->setConfigFlags( StoreNewItemsInArmouryChest );
      while( player->getFreeContainerSlot( 3300 ).second >= 0 )
        if( !player->addItem( 4422 ) )
          return false;
      auto overflow = player->addItem( 4430 );
      return overflow && player->getItemAt( bag, slot ) == overflow &&
             player->swapItem( bag, slot, GearSet0, Ring1 ) == Entity::Player::InvSlotPair{ bag, slot } &&
             player->getItemAt( bag, slot ) == copper && player->getItemAt( GearSet0, Ring1 ) == overflow;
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
    if( !checkAdditionalActions() )
    {
      Logger::error( "Cross-class eligibility, swap or database reload failed" );
      return false;
    }

    auto pPlayer = Entity::make_Player();

    // Reserve the unassigned character ID for this fixture only when it is unused.
    auto& db = Service< Db::DbWorkerPool< Db::ZoneDbConnection > >::ref();
    auto pRows = db.query( "SELECT (SELECT COUNT(*) FROM charaglobalitem WHERE CharacterId = 0) + "
                           "(SELECT COUNT(*) FROM charaiteminventory WHERE CharacterId = 0)" );
    if( pPlayer->getCharacterId() || !pRows || !pRows->next() || pRows->getUInt( 1 ) )
      return false;

    pRows.reset();

    db.directExecute( "INSERT INTO charaiteminventory (CharacterId, storageId) "
                      "VALUES (0, 0), (0, 2001), (0, 3207), (0, 3208), (0, 3209), (0, 3300), (0, 3500)" );
    pPlayer->initInventory();
    bool passed = checkAwards( *pPlayer );
    if( passed && !checkAccessoryTabs( *pPlayer ) )
    {
      Logger::error( "Accessory armoury routing or login repair failed" );
      passed = false;
    }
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

    if( passed )
    {
      pPlayer->setClassJob( ClassJob::Arcanist );
      pPlayer->setLevel( 30 );
      auto pJob = Service< Data::ExdData >::ref().getRow< Excel::ClassJob >( static_cast< uint8_t >( ClassJob::Scholar ) );
      if( !pJob || !pPlayer->isClassJobUnlocked( ClassJob::Arcanist ) ||
          pPlayer->isClassJobUnlocked( ClassJob::Summoner ) || pPlayer->isClassJobUnlocked( ClassJob::Scholar ) ||
          pPlayer->isClassJobUnlocked( static_cast< ClassJob >( 255 ) ) ||
          !pPlayer->addItem( pJob->data().JobCrystalItemId ) || !pPlayer->isClassJobUnlocked( ClassJob::Scholar ) ||
          pPlayer->isClassJobUnlocked( ClassJob::Summoner ) )
      {
        Logger::error( "Shared class level and separate job crystal checks failed" );
        passed = false;
      }
    }

    if( passed && !checkWorkshop( *pPlayer ) )
    {
      Logger::error( "Workshop harvest, cooldown, stock validation or synthesis failed" );
      passed = false;
    }
    if( passed && !checkEquipment( *pPlayer ) )
    {
      Logger::error( "Equipped gear repair or materia melding failed" );
      passed = false;
    }
    if( passed && !checkConsumables( *pPlayer ) )
    {
      Logger::error( "Consumable item actions failed" );
      passed = false;
    }
    if( passed && !checkRingSwaps() )
    {
      Logger::error( "Equipped ring swap, client slot update or full ring tab fallback failed" );
      passed = false;
    }
    db.directExecute( "DELETE FROM charaiteminventory WHERE CharacterId = 0 AND storageId IN (0, 2001, 3207, 3208, 3209, 3300, 3500)" );
    db.directExecute( "DELETE FROM charaglobalitem WHERE CharacterId = 0" );
    if( passed )
      Logger::info( "Crystal stacks, legacy bag recovery, armoury categories, opt-out, overflow and inventory reload passed" );
    return passed;
  }
}// namespace Sapphire::World::Tests
