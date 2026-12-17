#include "Dungeon.h"
#include "InstanceContent.h"

#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Exd/ExdData.h>
#include <Manager/ItemMgr.h>
#include <Manager/LootTableMgr.h>
#include <Network/PacketWrappers/LootPacket.h>
#include <Random/RNGMgr.h>
#include <Service.h>
#include <WorldServer.h>
#include <xiv_offline/OfflineParty.h>

#include <algorithm>
#include <atomic>

namespace Sapphire::World
{
  namespace
  {
    constexpr size_t MaxLootEntries = 16;
    constexpr uint32_t RollTimeSeconds = 300;

    using Network::Packets::WorldPackets::Client::LootAction;

    enum class LootPermission : uint8_t
    {
      Need = 0,
      Greed = 1,
      Pass = 19
    };

    LootPermission getPermission( Entity::Player& player, uint32_t itemId )
    {
      auto& exd = Common::Service< Data::ExdData >::ref();
      auto pItem = exd.getRow< Excel::Item >( itemId );
      if( !pItem )
        return LootPermission::Pass;

      if( pItem->data().OnlyOne )
      {
        Inventory::InventoryContainerPair location;
        const auto armory = static_cast< Common::InventoryType >( Manager::ItemMgr::getCharaEquipSlotCategoryToArmoryId( pItem->data().Slot ) );
        if( player.findFirstItemWithId( itemId, location, { Common::Bag0, Common::Bag1, Common::Bag2, Common::Bag3, Common::GearSet0, armory } ) )
          return LootPermission::Pass;
      }

      auto pJobs = exd.getRow< Excel::ClassJobCategory >( pItem->data().CondClassJob );
      const auto job = static_cast< size_t >( player.getClass() );
      if( !pJobs || job >= std::size( pJobs->data().ClassJob ) || !pJobs->data().ClassJob[ job ] )
        return LootPermission::Greed;
      return LootPermission::Need;
    }
  }// namespace

  bool Dungeon::canRoll( const Entity::Player& player ) const
  {
    return player.getTerritoryId() == m_instance.getGuId() && m_instance.isPlayerBound( player.getId() ) &&
           !OfflineParty::isCompanion( player.getId() );
  }

  std::vector< Dungeon::LootRight > Dungeon::getLootRights( Entity::Player& player ) const
  {
    std::vector< LootRight > rights;
    if( !canRoll( player ) )
      return rights;

    for( const auto& drop : m_drops )
    {
      if( rights.size() >= MaxLootEntries )
        break;

      LootRight right{};
      right.TreasureId = drop.treasureId;
      right.Slot = drop.slot;
      right.ItemId = drop.item;
      right.Quantity = 1;
      right.Order = drop.order;
      right.TimeLimit = RollTimeSeconds;
      right.TimeLeft = drop.expiresAt > m_tickCount ? static_cast< float >( drop.expiresAt - m_tickCount ) / 1000.f : 0.f;
      right.Right = static_cast< uint8_t >( getPermission( player, drop.item ) );
      right.Valid = 1;
      rights.push_back( right );
    }
    return rights;
  }

  void Dungeon::sendLootRights( Entity::Player& player ) const
  {
    if( !player.isConnected() || m_drops.empty() )
      return;

    auto& server = Common::Service< WorldServer >::ref();
    for( const auto& right : getLootRights( player ) )
    {
      auto pPacket = Network::Packets::makeZonePacket< LootRight >( player.getId() );
      pPacket->data() = right;
      server.queueForPlayer( player.getCharacterId(), pPacket );
    }
  }

  void Dungeon::sendLootResult( uint32_t treasureId, uint8_t slot, uint32_t winnerId ) const
  {
    using namespace Network::Packets::WorldPackets::Server;
    for( const auto& [ id, pPlayer ] : m_instance.getPlayers() )
    {
      if( !pPlayer || !pPlayer->isConnected() || !canRoll( *pPlayer ) )
        continue;

      auto pPacket = makeLootResult( id, treasureId, slot, winnerId );
      Common::Service< WorldServer >::ref().queueForPlayer( pPlayer->getCharacterId(), pPacket );
    }
  }

  void Dungeon::awardTreasure()
  {
    for( auto& treasure : m_treasure )
    {
      if( treasure.awarded || m_instance.getEncounter( treasure.encounter )->getStatus() != Encounter::EncounterStatus::SUCCESS )
        continue;
      treasure.awarded = true;
      auto& loot = Common::Service< Manager::LootTableMgr >::ref();
      const auto results = loot.rollLoot( treasure.table );
      if( results.items.empty() )
        continue;

      // A delayed selection from a previous duty must not match a new coffer.
      static std::atomic_uint32_t nextTreasureId{ 0 };
      uint32_t treasureId = 0;
      uint8_t slot = 0;
      for( const auto& item : results.items )
      {
        for( uint32_t i = 0; i < item.quantity; ++i )
        {
          if( !slot )
            treasureId = ++nextTreasureId;
          m_drops.push_back( { treasureId, slot++, item.id, ++m_nextOrder, m_tickCount + RollTimeSeconds * 1000 } );
        }
      }
      for( const auto& [ id, pPlayer ] : m_instance.getPlayers() )
        if( pPlayer )
          sendLootRights( *pPlayer );
    }
  }

  std::string Dungeon::vote( Entity::Player& player, const std::string& choice )
  {
    if( !canRoll( player ) || m_drops.empty() )
      return "No treasure awaiting a roll.";

    const auto& drop = m_drops.front();
    LootAction action;
    if( choice == "need" )
      action = LootAction::Need;
    else if( choice == "greed" )
      action = LootAction::Greed;
    else if( choice == "pass" )
      action = LootAction::Pass;
    else
    {
      auto pItem = Common::Service< Data::ExdData >::ref().getRow< Excel::Item >( drop.item );
      if( !pItem )
        return "Unknown treasure item.";
      const std::string item = pItem->getString( pItem->data().Text.SGL );
      return "Treasure (" + std::to_string( m_drops.size() ) + ") - " + item + ". Use !loot need, !loot greed or !loot pass.";
    }

    return selectLoot( player, drop.treasureId, drop.slot, static_cast< uint8_t >( action ) );
  }

  std::string Dungeon::selectLoot( Entity::Player& player, uint32_t treasureId, uint32_t slot, uint8_t action )
  {
    const auto choice = static_cast< LootAction >( action );
    if( !canRoll( player ) || ( choice != LootAction::Need && choice != LootAction::Greed && choice != LootAction::Pass ) )
      return {};

    const auto end = m_drops.begin() + std::min( MaxLootEntries, m_drops.size() );
    auto it = std::find_if( m_drops.begin(), end, [ treasureId, slot ]( const Drop& drop ) {
      return drop.treasureId == treasureId && drop.slot == slot;
    } );
    if( it == end )
      return {};

    auto& drop = *it;
    const auto itemId = drop.item;
    auto pItem = Common::Service< Data::ExdData >::ref().getRow< Excel::Item >( itemId );
    if( !pItem )
      return "Unknown treasure item.";
    const std::string item = pItem->getString( pItem->data().Text.SGL );
    const auto permission = getPermission( player, itemId );
    if( choice != LootAction::Pass && permission == LootPermission::Pass )
      return "You already have this unique item.";
    if( choice == LootAction::Need && permission != LootPermission::Need )
      return "Your current job cannot roll Need on this item.";

    // Retrying a failed inventory write must not generate a different roll.
    if( !drop.playerRoll )
    {
      auto roll = Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 99 );
      drop.playerRoll = roll.next();
      for( auto& pMember : OfflineParty::getLootCandidates( player, itemId ) )
      {
        const auto value = roll.next();
        if( value > drop.companionRoll )
        {
          drop.companionRoll = value;
          drop.winner = pMember;
        }
      }
    }
    const auto playerRoll = choice == LootAction::Need ? drop.playerRoll : 0;
    auto pWinner = drop.companionRoll > playerRoll ? drop.winner.lock() : nullptr;
    const auto best = pWinner ? drop.companionRoll : playerRoll;
    std::string result;
    if( pWinner )
    {
      if( !OfflineParty::grantLoot( player, pWinner->getId(), itemId ) )
        return "Could not save companion gear. The item is still pending.";
      result = pWinner->getName() + " won " + item;
    }
    else if( choice != LootAction::Pass )
    {
      if( !player.addItem( itemId ) )
        return "Cannot receive treasure. Free up inventory space and try again.";
      result = "You won " + item;
    }
    else
      result = "Passed on " + item;

    if( best )
      result += " (Need " + std::to_string( best ) + ")";
    else if( choice == LootAction::Greed )
      result += " (Greed " + std::to_string( drop.playerRoll ) + ")";

    if( player.isConnected() )
    {
      using namespace Network::Packets::WorldPackets::Server;
      auto pPacket = makeLootActionResult( player.getId(), treasureId, drop.slot, choice, static_cast< uint8_t >( drop.playerRoll ) );
      Common::Service< WorldServer >::ref().queueForPlayer( player.getCharacterId(), pPacket );
    }

    const auto winnerId = pWinner ? pWinner->getId() : ( choice == LootAction::Pass ? 0 : player.getId() );
    sendLootResult( treasureId, drop.slot, winnerId );
    m_drops.erase( it );
    if( m_drops.size() >= MaxLootEntries || pItem->data().OnlyOne )
      sendLootRights( player );
    return result;
  }
}// namespace Sapphire::World
