#pragma once

#include <Actor/Player.h>
#include <Inventory/Item.h>

namespace Sapphire::World::Ixal
{
  struct Recipe
  {
    uint32_t product;
    uint32_t quest;
    uint8_t sequence;
    uint32_t facility;
    uint32_t material;
    uint8_t amount;
    uint32_t status;
    bool hq;

    // The sample from Reaching for Cloud Nine is inspected before the final
    // hand-in. Allow a replacement if the player loses it between the two.
    constexpr bool active( uint8_t seq ) const
    {
      return sequence == seq || ( quest == 67023 && seq == 4 );
    }
  };

  constexpr uint32_t Gloves = 8568;

  // One entry per product. All eight disciplines use the same component
  // and facility, but the Recipe sheet supplies class-specific crystals.
  inline constexpr Recipe components[] = {
    { 8091, 67030, 255, 1000656, 8052, 1, 547, false },
    { 8092, 67031, 255, 1000656, 8053, 1, 547, false },
    { 8093, 67032, 255, 1009217, 8054, 2, 548, false },
    { 8094, 67033, 255, 1009217, 8055, 3, 548, false },
    { 8095, 67040, 255, 1009218, 8056, 3, 549, true },
    { 8096, 67041, 255, 1009218, 8057, 2, 549, true },
    { 8097, 67042, 255, 1009218, 8058, 1, 549, true },
    { 8098, 67043, 255, 1009218, 8059, 1, 549, true },
    { 8099, 67044, 255, 1009218, 8060, 2, 549, true },
    { 8100, 67050, 255, 1009219, 8061, 2, 550, true },
    { 8101, 67051, 255, 1009219, 8062, 2, 550, true },
    { 8102, 67052, 255, 1009219, 8063, 1, 550, true },
    { 8103, 67053, 255, 1009219, 8064, 1, 550, true },
    { 8104, 67054, 255, 1009219, 8065, 1, 550, true },
    { 8105, 67034, 255, 1009218, 8066, 4, 549, true },
    { 8106, 67035, 255, 1009218, 8067, 4, 549, true },
    { 8107, 67036, 255, 1009218, 8068, 1, 549, true },
    { 8108, 67037, 255, 1009218, 8069, 3, 549, true },
    { 8109, 67038, 255, 1009218, 8070, 2, 549, true },
    { 8110, 67039, 255, 1008945, 8071, 4, 549, true },
    { 8112, 67045, 255, 1009220, 8072, 1, 551, true },
    { 8113, 67046, 255, 1009220, 8073, 2, 551, true },
    { 8114, 67047, 255, 1009220, 8074, 1, 551, true },
    { 8115, 67048, 255, 1009220, 8075, 2, 551, true },
    { 8117, 67049, 255, 1009220, 8076, 1, 551, true },
    { 8118, 67055, 255, 1009220, 8077, 2, 551, true },
    { 8120, 67056, 255, 1009221, 8078, 1, 552, true },
    { 8121, 67057, 255, 1009221, 8079, 2, 552, true },
    { 8122, 67058, 255, 1009221, 8080, 2, 552, true },
    { 8123, 67059, 255, 1009221, 8081, 3, 553, true },
    { 8125, 67102, 255, 1009221, 8082, 2, 553, true },
    { 8126, 67103, 255, 1009221, 8083, 1, 554, true },
    { 8127, 67104, 255, 1009221, 8084, 2, 554, true },
    { 8129, 67023, 3, 1009218, 8085, 1, 549, false },
    { 8130, 67024, 255, 1009217, 8086, 1, 548, true },
    { 8131, 67025, 255, 1009218, 8087, 1, 549, true },
    { 8132, 67027, 3, 1008945, 8088, 4, 547, true },
    { 8133, 67029, 2, 1009218, 8089, 1, 549, true },
    { 8134, 67029, 13, 1009199, 8090, 1, 549, true },
  };

  constexpr const Recipe* recipe( uint32_t product )
  {
    for( const auto& entry : components )
      if( entry.product == product )
        return &entry;
    return nullptr;
  }

  // The workshop checks the player's actual class, tool and position before
  // advancing these event-item counters. The next trade reads different slots.
  struct Gathering
  {
    uint32_t quest;
    uint8_t sequence;
    Common::ClassJob job;
    uint32_t marker;
    uint32_t item;
    uint32_t second;
    uint8_t count;
  };

  inline constexpr Gathering requests[] = {
    { 67034, 1, Common::ClassJob::Botanist, 4890878, 2001388, 2001389, 15 },
    { 67035, 1, Common::ClassJob::Miner,    4890884, 2001391, 2001392, 15 },
    { 67045, 2, Common::ClassJob::Fisher,   4890533, 2001410, 0, 2 },
    { 67046, 2, Common::ClassJob::Botanist, 4890539, 2001412, 2001413, 15 },
    { 67047, 2, Common::ClassJob::Miner,    4890540, 2001415, 2001416, 15 },
    { 67050, 1, Common::ClassJob::Fisher,   4891476, 2001398, 0, 1 },
    { 67056, 1, Common::ClassJob::Fisher,   4891508, 2001422, 0, 3 },
    { 67057, 1, Common::ClassJob::Botanist, 4891510, 2001424, 2001425, 15 },
    { 67058, 1, Common::ClassJob::Miner,    4891517, 2001426, 2001427, 15 }
  };

  inline bool gather( Quest& quest, const Gathering& request, uint32_t item )
  {
    if( !item || quest.getId() != static_cast< uint16_t >( request.quest ) || quest.getSeq() != request.sequence )
      return false;
    const bool paired = request.second != 0;
    if( item == request.item && paired && quest.getUI8BH() < request.count )
    {
      quest.setUI8BH( quest.getUI8BH() + 1 );
      if( request.sequence == 2 )
        quest.setUI8CH( quest.getUI8BH() );
      else
        quest.setUI8BL( quest.getUI8BH() );
    }
    else if( item == ( paired ? request.second : request.item ) && quest.getUI8AL() < ( paired ? 5 : request.count ) )
    {
      quest.setUI8AL( quest.getUI8AL() + 1 );
      if( paired && request.sequence == 2 )
        quest.setUI8CL( quest.getUI8AL() );
      else if( paired )
        quest.setUI8CH( quest.getUI8AL() );
      else if( request.quest == 67056 )
        quest.setUI8BH( quest.getUI8AL() );
      else
        quest.setUI8BL( quest.getUI8AL() );
    }
    else
      return false;
    if( paired ? quest.getUI8BH() == request.count && quest.getUI8AL() == 5 : quest.getUI8AL() == request.count )
    {
      quest.setUI8A( 0 );
      quest.setUI8BH( request.quest == 67056 ? 3 : paired && request.sequence == 1 ? 15 : 1 );
      quest.setUI8BL( paired && request.sequence == 2 ? 15 : paired ? 5 : request.quest == 67056 ? 0 : request.count );
      quest.setUI8C( 0 );
      if( paired && request.sequence == 2 )
        quest.setUI8CH( 5 );
      quest.setSeq( request.sequence + 1 );
    }
    return true;
  }

  inline bool canCraft( Entity::Player& player, const Recipe& entry )
  {
    auto quest = player.getQuest( entry.quest );
    if( !quest || !entry.active( quest->getSeq() ) || !player.hasStatusEffect( entry.status ) )
      return false;
    auto hands = player.getItemAt( Common::GearSet0, Common::GearSetSlot::Hands );
    return hands && hands->getId() == Gloves;
  }
}
