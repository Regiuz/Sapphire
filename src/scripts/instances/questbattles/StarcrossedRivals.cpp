#include "TimelineQuestBattle.h"
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class StarcrossedRivals : public ScriptAPI::TimelineQuestBattle
{
public:
  StarcrossedRivals() : TimelineQuestBattle( 32, "StarcrossedRivals", { -154.948f, 25.276f, -358.546f }, 4, 255 )
  { }

  void onInit( QuestBattle& instance ) override
  {
    TimelineQuestBattle::onInit( instance );

  }

};

EXPOSE_SCRIPT( StarcrossedRivals );