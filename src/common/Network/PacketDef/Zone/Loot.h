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

  struct FFXIVIpcTreasureCheckCommand : FFXIVIpcBasePacket< TreasureCheckCommand >
  {
    uint32_t TreasureId;
    uint32_t Padding;
  };
  static_assert( sizeof( FFXIVIpcTreasureCheckCommand ) == 8 );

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
  struct FFXIVIpcCreateTreasure : FFXIVIpcBasePacket< CreateTreasure >
  {
    uint32_t BaseId;
    uint32_t TreasureId;
    uint32_t LayoutId;
    uint16_t Dir;
    uint8_t Index;
    uint8_t Opened;
    uint8_t Unknown1;
    uint8_t ItemCount;
    uint8_t Level;
    uint8_t Unknown2;
    uint8_t FadeOnOpen;
    uint8_t Visibility;
    uint16_t Padding;
    float TimeLeft;
    float TimeLimit;
    float TotalTime;
    uint32_t OwnerId;
    uint16_t Model;
    uint16_t Flags;
    uint16_t Pos[3];
    uint16_t Padding1;
    uint32_t Items[16];
    uint32_t Padding2;
  };
  static_assert( sizeof( FFXIVIpcCreateTreasure ) == 120 );
  static_assert( offsetof( FFXIVIpcCreateTreasure, Index ) == 14 );
  static_assert( offsetof( FFXIVIpcCreateTreasure, Pos ) == 44 );
  static_assert( offsetof( FFXIVIpcCreateTreasure, Items ) == 52 );

  struct FFXIVIpcOpenTreasure : FFXIVIpcBasePacket< OpenTreasure >
  {
    float TimeLeft;
    float TimeLimit;
    float TotalTime;
    uint32_t Padding;
    uint32_t TreasureId;
    uint32_t Padding1;
  };
  static_assert( sizeof( FFXIVIpcOpenTreasure ) == 24 );
  static_assert( offsetof( FFXIVIpcOpenTreasure, TreasureId ) == 16 );

  struct FFXIVIpcLootItems : FFXIVIpcBasePacket< LootItems >
  {
    uint32_t TreasureId;
    uint8_t ItemCount;
    uint8_t Padding[3];
    float TimeLeft;
    float TimeLimit;
    float TotalTime;
    uint32_t Items[16];
    uint32_t Padding1;
  };
  static_assert( sizeof( FFXIVIpcLootItems ) == 88 );
  static_assert( offsetof( FFXIVIpcLootItems, Items ) == 20 );

  struct FFXIVIpcTreasureFadeOut : FFXIVIpcBasePacket< TreasureFadeOut >
  {
    uint32_t Padding[2];
  };

  struct FFXIVIpcLootRight : FFXIVIpcBasePacket< LootRight >
  {
    uint32_t TreasureId;
    uint32_t ItemId;
    uint32_t GlamourId;
    float TimeLeft;
    float TimeLimit;
    float TotalTime;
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
    uint8_t Roll;
    uint8_t Padding1[3];
  };
  static_assert( sizeof( FFXIVIpcLootResult ) == 16 );
}
