#include "quest/QuestRoute.h"

using namespace Sapphire;

// Way of the Marauder
class ClsExc011 : public ScriptAPI::QuestRoute
{
public:
  ClsExc011() : QuestRoute( 65846 )
  {
    step( 0, Trigger::Talk, 1000926, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 2 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setLevelForClass( 1, Common::ClassJob::Marauder );
    player.addGearSet();
  }
};

EXPOSE_SCRIPT( ClsExc011 );
