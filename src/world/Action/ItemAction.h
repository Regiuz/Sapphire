#pragma once

#include "Action.h"
#include <Exd/Structs.h>

namespace Sapphire::Data
{
  struct ItemAction;
  using ItemActionPtr = std::shared_ptr< ItemAction >;
}

namespace Sapphire::World::Action
{
  class ItemAction : public Action
  {
  public:
    ItemAction( Entity::CharaPtr source, uint32_t itemKey, uint16_t itemSourceSlot,
                uint16_t itemSourceContainer, uint16_t requestId );
    virtual ~ItemAction() = default;

    static void applyBonuses( Entity::Player& player );

    void start() override;

    void execute() override;

    void interrupt() override;

  private:
    bool resolveSource( Entity::Player& player );
    void consumeItem( Entity::Player& player );
    void handleRecovery( Entity::Player& player );
    bool handleBonus( Entity::Player& player );
    void handleVFXItem();

    void handleCompanionItem();

    void handleMountItem();

    void handleSongItem();

  private:
    std::shared_ptr< Excel::ExcelStruct< Excel::ItemAction > > m_itemAction;

    uint32_t m_itemKey;
    bool m_isHq;
    uint16_t m_itemSourceSlot;
    uint16_t m_itemSourceContainer;
  };
}