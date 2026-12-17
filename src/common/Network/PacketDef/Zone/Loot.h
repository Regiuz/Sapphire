#pragma once

#include <Common.h>
#include <Network/CommonNetwork.h>

namespace Sapphire::Network::Packets::WorldPackets::Client
{
  enum class LootAction : uint8_t
  {
    Need = 1,
    Greed = 2,
    Pass = 5
  };

  struct FFXIVIpcSelectLootAction : FFXIVIpcBasePacket< SelectLootAction >
  {
    uint32_t TreasureId;
    uint32_t Slot;
    uint8_t Action;
    uint8_t Padding[7];
  };
  static_assert( sizeof( FFXIVIpcSelectLootAction ) == 16 );
}

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  struct FFXIVIpcLootRight : FFXIVIpcBasePacket< LootRight >
  {
    uint32_t TreasureId;
    uint32_t ItemId;
    uint32_t GlamourId;
    float TimeLeft;
    uint32_t Unknown;
    float TimeLimit;
    uint16_t Quantity;
    uint8_t Slot;
    uint8_t Right;
    uint8_t Choice;
    uint8_t Valid;
    uint8_t Unknown1;
    uint8_t OpenWindow;
    uint8_t Roll;
    uint8_t Unknown2;
    uint8_t LootMode;
    uint8_t Stain;
    uint32_t Order;
    uint16_t Materia[5];
    uint8_t Padding[6];
  };
  static_assert( sizeof( FFXIVIpcLootRight ) == 56 );

  struct FFXIVIpcLootActionResult : FFXIVIpcBasePacket< LootActionResult >
  {
    uint32_t TreasureId;
    uint32_t Slot;
    uint8_t Result;
    uint8_t Roll;
    uint8_t Padding[6];
  };
  static_assert( sizeof( FFXIVIpcLootActionResult ) == 16 );

  struct FFXIVIpcLootResult : FFXIVIpcBasePacket< LootResult >
  {
    uint32_t TreasureId;
    uint8_t Slot;
    uint8_t Padding[3];
    uint32_t WinnerId;
    uint32_t Unknown;
  };
  static_assert( sizeof( FFXIVIpcLootResult ) == 16 );
}
