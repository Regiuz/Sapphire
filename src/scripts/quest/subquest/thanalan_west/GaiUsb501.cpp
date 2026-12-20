#include "quest/QuestRoute.h"

using namespace Sapphire;

// Trauma Queen
class GaiUsb501 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb501() : QuestRoute( 66406 )
  {
    step( 0, Trigger::Talk, 1006340, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006356, { rewards( 2 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 10 );
  }
};

EXPOSE_SCRIPT( GaiUsb501 );
