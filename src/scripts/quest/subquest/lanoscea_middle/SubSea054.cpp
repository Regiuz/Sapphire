#include "quest/QuestRoute.h"

using namespace Sapphire;

// Double Dealing
class SubSea054 : public ScriptAPI::QuestRoute
{
public:
  SubSea054() : QuestRoute( 66002 )
  {
    step( 0, Trigger::Talk, 1002626, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002640, { dialogue( 1 ) } ).withoutProgress();
    step( 1, Trigger::Emote, 1002640, { dialogue( 2 ) } ).when( 12 );
    step( 2, Trigger::Talk, 1002640, { dialogue( 18 ) } ).withoutProgress();

    // Only the three rescues count toward AL and the client's crew flags.
    step( 2, Trigger::Range, Camp ).ambush( 1, { 3931777, 3931779 } ).count( Counter::AH, 1 );
    step( 2, Trigger::Talk, 1002641, { dialogue( 8 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1002642, { dialogue( 11 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1002643, { dialogue( 14 ) } ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Talk, 1002640, { dialogue( 24 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2001279 )
      .interact( 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1002630, { prompt( 33 ), dialogue( 34 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1002626, { prompt( 36 ), rewards( 37 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == 2 && actorId >= 1002641 && actorId <= 1002643 && !quest.getUI8AH() )
    {
      // A player logging back in at the camp may not cross the range again.
      // Finish the talk first so quest enemies keep the camp range as
      // their trigger instead of inheriting the crew member's layout.
      if( auto event = player.getEvent( getId() ); event && event->getEventType() == Event::EventHandler::Talk )
        eventMgr().eventFinish( player, getId(), 1 );
      onWithinRange( quest, player, getId(), Camp, 0, 0, 0 );
      return;
    }
    QuestRoute::onTalk( quest, player, actorId );
  }

private:
  static constexpr uint32_t Camp = 3929588;
};

EXPOSE_SCRIPT( SubSea054 );
