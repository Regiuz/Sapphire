#pragma once

#include <algorithm>
#include "UpdateInventorySlotPacket.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  struct GearSetPackets
  {
    std::vector< std::shared_ptr< UpdateInventorySlotPacket > > clears;
    std::vector< std::shared_ptr< UpdateInventorySlotPacket > > updates;
    std::vector< std::shared_ptr< ZoneChannelPacket< FFXIVIpcItemOperation > > > operations;
    std::shared_ptr< ZoneChannelPacket< FFXIVIpcItemOperationBatch > > batch;

    GearSetPackets( Entity::Player& player, Entity::Player::GearSetChanges before )
    {
      // Resolve equipment first, even when a bag sorts before GearSet0.
      // A displaced piece can move again (crossed rings or bag fallback).
      using Location = Entity::Player::InvSlotPair;
      auto findSource = [&]( const ItemPtr& item ) {
        return std::find_if( before.begin(), before.end(), [&]( const auto& entry ) {
          return entry.second == item;
        } );
      };
      auto resolve = [&]( Location dst, ItemPtr& current )
      {
        const auto wanted = player.getItemAt( dst.first, dst.second );
        if( !wanted )
          return;
        // The destination may itself be the source of the next move (rings).
        auto source = findSource( wanted );
        if( source == before.end() )
          return;
        const auto& src = source->first;
        auto packet = makeZonePacket< FFXIVIpcItemOperation >( player.getId() );
        auto& op = packet->data();
        op.operationType = current ? Common::ITEM_OPERATION_TYPE_SWAPITEM : Common::ITEM_OPERATION_TYPE_MOVEITEM;
        op.srcEntity = op.dstEntity = player.getId();
        op.srcStorageId = src.first;
        op.srcContainerIndex = src.second;
        op.srcCatalogId = wanted->getId();
        op.srcStack = wanted->getStackSize();
        op.dstStorageId = dst.first;
        op.dstContainerIndex = dst.second;
        op.dstCatalogId = current ? current->getId() : 0;
        op.dstStack = current ? current->getStackSize() : 0;
        // 3.3 reports a main-hand swap from the equipped weapon to storage.
        if( current && dst.first == Common::GearSet0 && dst.second == Common::MainHand )
        {
          std::swap( op.srcStorageId, op.dstStorageId );
          std::swap( op.srcContainerIndex, op.dstContainerIndex );
          std::swap( op.srcCatalogId, op.dstCatalogId );
          std::swap( op.srcStack, op.dstStack );
        }
        operations.push_back( packet );
        if( src != dst )
          std::swap( source->second, current );
      };

      // Remember which self-swaps were requested before simulating moves.
      // Swapping two equipped rings already resolves the second ring.
      std::vector< std::pair< Location, bool > > targets;
      for( const auto& [ dst, current ] : before )
      {
        if( dst.first != Common::GearSet0 )
          continue;
        if( auto wanted = player.getItemAt( dst.first, dst.second ) )
        {
          targets.emplace_back( dst, wanted == current );
          // 3.3 clears incoming storage slots before GearSetEquipMsg,
          // except for a direct main-hand swap. Use the original location
          // so an intermediate ring or bag move cannot clear a second slot.
          auto source = findSource( wanted );
          if( source == before.end() || source->first.first == Common::GearSet0 )
            continue;
          const auto [ tab, index ] = source->first;
          if( dst.second != Common::MainHand || !player.getItemAt( tab, index ) )
            clears.push_back( std::make_shared< UpdateInventorySlotPacket >(
              player.getId(), index, tab, player.getNextInventorySequence() ) );
        }
        else if( current )
        {
          auto dest = std::find_if( before.begin(), before.end(), [&]( const auto& entry ) {
            const auto& loc = entry.first;
            return !entry.second && player.getItemAt( loc.first, loc.second ) == current;
          } );
          if( dest != before.end() )
            targets.emplace_back( dest->first, false );
        }
      }
      for( const auto& [ dst, retained ] : targets )
      {
        auto& current = before.at( dst );
        if( retained || current != player.getItemAt( dst.first, dst.second ) )
          resolve( dst, current );
      }
      for( auto& [ dst, current ] : before )
        if( dst.first != Common::GearSet0 && current != player.getItemAt( dst.first, dst.second ) )
          resolve( dst, current );

      // after_login_job_change.xml: each update has its own sequence, then
      // all moves share one operation ID. The snapshot clears empty gear.
      auto update = [&]( uint16_t tab, int16_t index ) {
        if( player.getItemAt( tab, index ) )
          updates.push_back( makeSlotUpdate( player, tab, index, player.getNextInventorySequence() ) );
      };
      for( const auto& packet : operations )
      {
        const auto& op = packet->data();
        if( op.srcStorageId == Common::GearSet0 && op.dstStorageId != Common::GearSet0 )
        {
          update( op.dstStorageId, op.dstContainerIndex );
          update( op.srcStorageId, op.srcContainerIndex );
        }
        else
        {
          update( op.srcStorageId, op.srcContainerIndex );
          update( op.dstStorageId, op.dstContainerIndex );
        }
      }

      const auto sequence = player.getNextInventorySequence();
      for( const auto& packet : operations )
        packet->data().contextId = sequence;
      batch = makeZonePacket< FFXIVIpcItemOperationBatch >( player.getId() );
      auto& end = batch->data();
      end.contextId = end.operationId = sequence;
      end.operationType = Common::ITEM_OPERATION_TYPE_EQUIPMANNEQUIN;
      end.packetNum = static_cast< uint8_t >( operations.size() + 1 );
    }
  };
}
