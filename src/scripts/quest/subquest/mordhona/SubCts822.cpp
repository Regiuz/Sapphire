#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Legend for a Legend
class SubCts822 : public ScriptAPI::QuestRoute
{
public:
  SubCts822() : QuestRoute( 65968 )
  {
    step( 0, Trigger::Talk, 1008278, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 2005120, { dialogue( 2, NONE ) } ).withoutProgress();
    step( SeqFinish, Trigger::UseItem, 2005120, { rewards( 3 ) } );
  }

  Event::EventHandler::QuestAvailability getQuestAvailability( Entity::Player& player, uint32_t ) override
  {
    // Aithon, Xanthos, Gullfaxi, Enbarr, Markab and Boreas.
    for( auto mount : { 28, 29, 30, 31, 40, 43 } )
      if( !player.hasMount( mount ) )
        return Event::EventHandler::QuestAvailability::Invisible;
    return Event::EventHandler::QuestAvailability::Available;
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() || getQuestAvailability( player, getId() ) == Event::EventHandler::QuestAvailability::Available )
      QuestRoute::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( SubCts822 );
