#include "quest/QuestRoute.h"

using namespace Sapphire;

// Presence of the Enemy
class GaiUsa105 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa105() : QuestRoute( 66255 )
  {
    step( 0, Trigger::Talk, 1000580, { prompt( 0 ), dialogue( 1 ) } );
    constexpr uint32_t witnesses[] = { 1000585, 1000277, 1000553, 1000545 };
    for( uint8_t i = 0; i < 4; ++i )
      step( 1, Trigger::Talk, witnesses[ i ], { dialogue( 2 + i ) } ).count( Counter::AL, 4, i + 1 );
    step( 2, Trigger::Talk, 1000580, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 2001918, { dialogue( 9 ) } )
      .interact( 7 ).ambush( 1, { 4278151, 4278153, 4278162, 4278167 } ).guardedBy( 4289786 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000580, { prompt( 12 ), rewards( 13 ) } );
  }

  void onWithinRange( World::Quest& quest, Entity::Player& player, uint32_t eventId, uint32_t range,
                      float x, float y, float z ) override
  {
    QuestRoute::onWithinRange( quest, player, eventId, range, x, y, z );
    if( quest.getSeq() == 3 && range == 4289786 && quest.getUI8AL() == 0 && player.getEvent( getId() ) )
      eventMgr().playQuestScene( player, getId(), 7, HIDE_HOTBAR );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actor ) override
  {
    QuestRoute::onTalk( quest, player, actor );
    if( quest.getSeq() == 3 && actor == 2001918 && quest.getUI8AL() < 4 )
      eventMgr().playQuestScene( player, getId(), 8, HIDE_HOTBAR );
  }
};

EXPOSE_SCRIPT( GaiUsa105 );
