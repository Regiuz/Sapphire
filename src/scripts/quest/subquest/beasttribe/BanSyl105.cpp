#include "quest/QuestRoute.h"

using namespace Sapphire;

// Giddy for Goobbues
class BanSyl105 : public ScriptAPI::QuestRoute
{
public:
  BanSyl105() : QuestRoute( 66797 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008332, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2003237 ).when( 1765 ).count( Counter::AH, 2, 1 );
    step( 2, Trigger::Hit, 2003238 ).when( 1765 ).count( Counter::AH, 2, 2 );
    step( 2, Trigger::Hit, 2003239 ).when( 1765 ).count( Counter::AH, 2, 3 );
    step( 2, Trigger::Hit, 2003240 ).when( 1765 ).count( Counter::AH, 2, 4 );
    step( 2, Trigger::Hit, 2003241 ).when( 1765 ).count( Counter::AH, 2, 5 );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 34 ) } );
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
    if( quest.getSeq() == 2 && target == 1008332 )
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

EXPOSE_SCRIPT( BanSyl105 );
