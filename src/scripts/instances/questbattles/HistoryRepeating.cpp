#include "TimelineQuestBattle.h"

using namespace Sapphire;

class HistoryRepeating : public ScriptAPI::TimelineQuestBattle
{
public:
  HistoryRepeating() : TimelineQuestBattle( 86, "HistoryRepeating", { -306.f, -42.f, 699.f }, 3, 4 )
  { }
};

EXPOSE_SCRIPT( HistoryRepeating );
