#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sing Me Another Song
class SubCts820 : public ScriptAPI::QuestRoute
{
public:
  SubCts820() : QuestRoute( 67095 )
  {
    step( 0, Trigger::Talk, 1006950, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008278, { rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }

  void completed( Entity::Player& player ) override
  {
    for( uint32_t content = 30012; content <= 30015; ++content )
      player.getDutyProgress().unlock( player, content );
  }
};

EXPOSE_SCRIPT( SubCts820 );
