#pragma once

#include "quest/QuestRoute.h"
#include <Quest/Ixal.h>
#include <Manager/PlayerMgr.h>
#include <StatusEffect/StatusEffect.h>

namespace Sapphire::ScriptAPI
{
  class IxalQuest : public QuestRoute
  {
  public:
    explicit IxalQuest( uint32_t id ) : QuestRoute( id ) {}

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
    {
      // The facility remains usable after a disconnect, expired buff or full bag.
      if( auto entry = activeRecipe( quest ); entry && target == entry->facility )
      {
        provision( player, *entry );
        eventMgr().eventFinish( player, getId(), 0 );
        return;
      }
      QuestRoute::onTalk( quest, player, target );
    }

  protected:
    void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
    {
      if( !player.getCharacterId() )
        return;
      if( getId() == 67023 && quest.getSeq() == 1 )
        gloves( player );
      if( auto entry = activeRecipe( quest ) )
        provision( player, *entry );
    }

    Objective& delivery( uint8_t seq, uint32_t actor, std::initializer_list< Scene > scenes,
                         uint32_t product, bool inspect = false )
    {
      const auto& entry = *World::Ixal::recipe( product );
      return step( seq, Trigger::Talk, actor, scenes ).deliver( { { product, entry.amount, entry.hq } }, inspect );
    }

  private:
    const World::Ixal::Recipe* activeRecipe( World::Quest& quest )
    {
      for( const auto& entry : World::Ixal::components )
        if( entry.quest == getId() && entry.active( quest.getSeq() ) )
          return &entry;
      return nullptr;
    }

    static uint32_t owned( Entity::Player& player, uint32_t item, std::optional< bool > hq = std::nullopt )
    {
      uint32_t count = 0;
      for( const auto& [ bag, slot ] : player.getSlotsOfItemsInInventory( item ) )
        if( auto piece = player.getItemAt( bag, slot ); piece && ( !hq || piece->isHq() == *hq ) )
          count += piece->getStackSize();
      return count;
    }

    static void gloves( Entity::Player& player )
    {
      auto hands = player.getItemAt( Common::GearSet0, Common::GearSetSlot::Hands );
      for( uint16_t slot = 0; slot < 25; ++slot )
        if( auto item = player.getItemAt( Common::ArmoryHand, slot ); item && item->getId() == World::Ixal::Gloves )
          return;
      if( ( !hands || hands->getId() != World::Ixal::Gloves ) && !owned( player, World::Ixal::Gloves ) )
        player.addItem( World::Ixal::Gloves );
    }

    static void provision( Entity::Player& player, const World::Ixal::Recipe& entry )
    {
      gloves( player );
      const auto supplied = owned( player, entry.material, false ) +
                            owned( player, entry.product, entry.hq ? std::optional< bool >( true ) : std::nullopt );
      if( supplied < entry.amount && !player.addItem( entry.material, entry.amount - supplied ) )
      {
        World::Manager::PlayerMgr::sendServerNotice( player, "Make room in your inventory and speak to the attendant again." );
        return;
      }

      for( uint32_t id = 547; id <= 554; ++id )
        if( player.hasStatusEffect( id ) )
          player.removeSingleStatusEffectById( id );
      player.addStatusEffect( std::make_shared< StatusEffect::StatusEffect >( entry.status, player.getAsPlayer(),
                                                                            player.getAsPlayer(), 900000, 3000 ) );
      World::Manager::PlayerMgr::sendServerNotice( player,
        "Facility access granted for 15 minutes. Equip the Ehcatl wristgloves and use !ixal {} to craft each of {} component(s).",
        entry.product, entry.amount );
    }
  };
}
