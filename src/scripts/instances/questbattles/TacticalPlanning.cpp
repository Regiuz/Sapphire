#include "TimelineQuestBattle.h"

class TacticalPlanning : public Sapphire::ScriptAPI::TimelineQuestBattle
{
public:
  TacticalPlanning() : TimelineQuestBattle( 50, "TacticalPlanning", { -110.438f, 45.134f, -246.529f }, 4, 5 )
  {
  }
};

EXPOSE_SCRIPT( TacticalPlanning );
