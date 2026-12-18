#include "quest/QuestRoute.h"

using namespace Sapphire;

// Way of the Pugilist
class ClsPgl011 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl011() : QuestRoute( 66068 )
  {
    step( 0, Trigger::Talk, 1001286, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 1 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setLevelForClass( 1, Common::ClassJob::Pugilist );
    player.addGearSet();
  }
};

EXPOSE_SCRIPT( ClsPgl011 );
