#include "quest/QuestRoute.h"

using namespace Sapphire;

// Demolition Drake
class BanAma305 : public ScriptAPI::QuestRoute
{
public:
  BanAma305() : QuestRoute( 66782 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005860, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2003197 ).when( 1764 ).count( Counter::AH, 2, 1 );
    step( 2, Trigger::Hit, 2003199 ).when( 1764 ).count( Counter::AH, 2, 2 );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 11 ) } );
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
    if( quest.getSeq() == 2 && target == 1005860 )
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

EXPOSE_SCRIPT( BanAma305 );
