#include "quest/QuestRoute.h"

using namespace Sapphire;

// Way of the Fisher
class ClsFsh011 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh011() : QuestRoute( 66643 )
  {
    step( 0, Trigger::Talk, 1000859, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { rewards( 2 ) } );
  }

private:
  void completed( Entity::Player& player ) override
  {
    player.setLevelForClass( 1, Common::ClassJob::Fisher );
    player.addGearSet();
  }
};

EXPOSE_SCRIPT( ClsFsh011 );
