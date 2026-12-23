#include "quest/QuestRoute.h"

using namespace Sapphire;

// Singed Fur Their Own Good
class BanAma205 : public ScriptAPI::QuestRoute
{
public:
  BanAma205() : QuestRoute( 66772 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005848, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2003352 ).when( 1764 ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Hit, 2003353 ).when( 1764 ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Hit, 2003354 ).when( 1764 ).count( Counter::AH, 3, 3 );
    step( 2, Trigger::Hit, 2003355 ).when( 1764 ).count( Counter::AH, 3, 4 );
    step( 2, Trigger::Hit, 2003356 ).when( 1764 ).count( Counter::AH, 3, 5 );
    step( 2, Trigger::Hit, 2003357 ).when( 1764 ).count( Counter::AH, 3, 6 );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 33 ) } );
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
    if( quest.getSeq() == 2 && target == 1005848 )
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

EXPOSE_SCRIPT( BanAma205 );
