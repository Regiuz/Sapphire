#include "quest/QuestRoute.h"

using namespace Sapphire;

// Something to Sneeze At
class BanSyl205 : public ScriptAPI::QuestRoute
{
public:
  BanSyl205() : QuestRoute( 66807 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008334, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2003249 ).when( 1765 ).count( Counter::AH, 2, 1 );
    step( 2, Trigger::Hit, 2003250 ).when( 1765 ).count( Counter::AH, 2, 2 );
    step( 2, Trigger::Hit, 2003251 ).when( 1765 ).count( Counter::AH, 2, 3 );
    step( 2, Trigger::Hit, 2003252 ).when( 1765 ).count( Counter::AH, 2, 4 );
    step( 2, Trigger::Hit, 2003253 ).when( 1765 ).count( Counter::AH, 2, 5 );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 35 ) } );
  }

  void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
  {
    if( quest.getSeq() == 2 )
      player.setMount( 24 );
    else if( player.getCurrentMount() == 24 )
      player.setMount( 0 );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 && target == 1008334 )
    {
      player.setMount( 24 );
      eventMgr().eventFinish( player, getId(), 0 );
      return;
    }
    QuestRoute::onTalk( quest, player, target );
  }

  void onEObjHit( World::Quest& quest, Entity::Player& player, uint64_t actor, uint32_t action ) override
  {
    if( player.getCurrentMount() == 24 )
      QuestRoute::onEObjHit( quest, player, actor, action );
  }
};

EXPOSE_SCRIPT( BanSyl205 );
