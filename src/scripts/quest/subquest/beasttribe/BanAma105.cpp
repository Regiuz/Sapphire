#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fighting Firesand with Fire
class BanAma105 : public ScriptAPI::QuestRoute
{
public:
  BanAma105() : QuestRoute( 66762 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008327, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2003127 ).when( 1764 ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Hit, 2003128 ).when( 1764 ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Hit, 2003129 ).when( 1764 ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Hit, 2003130 ).when( 1764 ).count( Counter::AL, 3, 4 );
    step( 2, Trigger::Hit, 2003131 ).when( 1764 ).count( Counter::AL, 3, 5 );
    step( 2, Trigger::Hit, 2003132 ).when( 1764 ).count( Counter::AL, 3, 6 );
    step( 2, Trigger::Hit, 2003133 ).when( 1764 ).count( Counter::AL, 3, 7 );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 21 ) } );
  }

  void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
  {
    if( quest.getSeq() == 2 )
      player.setMount( 23 );
    else if( player.getCurrentMount() == 23 )
      player.setMount( 0 );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 && target == 1008327 )
    {
      player.setMount( 23 );
      eventMgr().eventFinish( player, getId(), 0 );
      return;
    }
    QuestRoute::onTalk( quest, player, target );
  }

  void onEObjHit( World::Quest& quest, Entity::Player& player, uint64_t actor, uint32_t action ) override
  {
    if( player.getCurrentMount() == 23 )
      QuestRoute::onEObjHit( quest, player, actor, action );
  }
};

EXPOSE_SCRIPT( BanAma105 );
