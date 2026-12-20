#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stash Saboteur
class GaiUsa209 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa209() : QuestRoute( 66268 )
  {
    step( 0, Trigger::Talk, 1000598, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    for( uint8_t i = 0; i < 3; ++i )
    {
      step( 1, Trigger::Talk, 2001942 + i, { dialogue( 2 + i * 2 ) } ).count( Counter::AH, 3, i + 1 ).withoutProgress();
      step( 1, Trigger::UseItem, 2001942 + i, { dialogue( 3 + i * 2 ) } )
        .count( Counter::AH, 3, i + 1 ).spend( Counter::CH );
    }
    step( SeqFinish, Trigger::Talk, 1000598, { rewards( 8 ) } );
  }

  void onEventGroundItem( World::Quest& quest, Entity::Player& player, Common::Vector3 pos ) override
  {
    static constexpr Common::QuestEobject cases[] = {
      { 2001942, 153, { -287.321f, 24.9025f, -194.148f }, 1.f },
      { 2001943, 153, { -294.333f, 24.2689f, -207.631f }, 1.f },
      { 2001944, 153, { -294.176f, 25.022f, -194.072f }, 1.f }
    };
    for( uint8_t i = 0; i < 3; ++i )
    {
      if( !quest.getBitFlag8( i + 1 ) && eventMgr().checkHitEobject( player, pos, cases[ i ] ) )
      {
        onEventItem( quest, player, 2001942 + i );
        return;
      }
    }
  }
};

EXPOSE_SCRIPT( GaiUsa209 );
