#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dishonor Before Death
class GaiUsb812 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb812() : QuestRoute( 66457 )
  {
    step( 0, Trigger::Talk, 1006440, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001019, { dialogue( 2, NONE ) } ).interact( 1 ).withoutProgress();
    step( 1, Trigger::UseItem, 2001019 );
    step( SeqFinish, Trigger::Talk, 1007818, { rewards( 4 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 12 );
  }
};

EXPOSE_SCRIPT( GaiUsb812 );
