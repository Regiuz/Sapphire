#include "IxalQuest.h"

using namespace Sapphire;

// Hot Cross Buns
class BanIxa303 : public ScriptAPI::IxalQuest
{
public:
  BanIxa303() : IxalQuest( 67052 )
  {
    step( 0, Trigger::Talk, 1009213, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 1 );
    step( 1, Trigger::Talk, 1006385, { dialogue( 2 ) } ).count( Counter::AL, 1 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 395, { dialogue( 4 ) } ).count( Counter::CH, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1009219, { prompt( 7 ), dialogue( 8 ) } );
    delivery( SeqFinish, 1009213, { prompt( 11 ), rewards( 12 ) }, 8102 );
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t ) override
  {
    // The knife targets a live entity. Fixed map-object lookups return zero.
    if( quest.getSeq() != 1 || !quest.getUI8CL() || quest.getUI8CH() || player.getTerritoryTypeId() != 155 )
      return;
    auto event = player.getEvent( getId() );
    auto area = teriMgr().getTerritoryByGuId( player.getTerritoryId() );
    if( !event || !area )
      return;
    auto target = area->getActiveBNpcByEntityId( static_cast< uint32_t >( event->getActorId() ) );
    if( !target || !target->isAlive() || target->getBNpcBaseId() != 395 || target->getBNpcNameId() != 784 ||
        target->getTriggerOwnerId() || Common::Util::distance( player.getPos(), target->getPos() ) > 10.f )
      return;
    IxalQuest::onEventItem( quest, player, target->getBNpcBaseId() );
  }
};

EXPOSE_SCRIPT( BanIxa303 );
