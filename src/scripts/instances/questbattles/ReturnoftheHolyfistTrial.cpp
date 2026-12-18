#include "TimelineQuestBattle.h"

class ReturnoftheHolyfistTrial : public Sapphire::ScriptAPI::TimelineQuestBattle
{
public:
  ReturnoftheHolyfistTrial() : TimelineQuestBattle( 33, "ReturnoftheHolyfistTrial", { -301.804f, 5.319f, 474.359f }, 3, 4 )
  {
  }
};

EXPOSE_SCRIPT( ReturnoftheHolyfistTrial );
