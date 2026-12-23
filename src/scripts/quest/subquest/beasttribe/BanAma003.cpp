#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ranger Rescue
class BanAma003 : public ScriptAPI::QuestRoute
{
public:
  BanAma003() : QuestRoute( 66755 )
  {
    step( 0, Trigger::Talk, 1005553, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005581, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2002956 ).when( 1764 ).count( Counter::AH, 3, 1 ).ambush( 1, { 4583667, 4583668, 4583669 } );
    step( 2, Trigger::Hit, 2002949 ).when( 1764 ).count( Counter::AH, 3, 2 ).ambush( 4, { 4583682, 4583683, 4583684 } );
    step( 2, Trigger::Hit, 2002950 ).when( 1764 ).count( Counter::AH, 3, 3 ).ambush( 17, { 4583685, 4583686, 4583687 } );
    step( 3, Trigger::Talk, 1005585, { dialogue( 17, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1005583, { dialogue( 21 ) } );
    step( 5, Trigger::Talk, 1005584, { dialogue( 20 ) } );
    step( 6, Trigger::Talk, 1008284, { dialogue( 22 ) } ).count( Counter::AL, 4, 1 );
    step( 6, Trigger::Talk, 1008285, { dialogue( 24 ) } ).count( Counter::AL, 4, 2 );
    step( 6, Trigger::Talk, 1008286, { dialogue( 26 ) } ).count( Counter::AL, 4, 3 );
    step( 6, Trigger::Talk, 1008287, { dialogue( 28 ) } ).count( Counter::AL, 4, 4 );
    step( 7, Trigger::Talk, 1005578, { dialogue( 31 ) } );
    step( SeqFinish, Trigger::Talk, 1005553, { rewards( 37 ) } );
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
    if( quest.getSeq() == 2 && target == 1005581 )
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

EXPOSE_SCRIPT( BanAma003 );
