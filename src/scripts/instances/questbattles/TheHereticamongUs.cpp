#include "TimelineQuestBattle.h"

using namespace Sapphire;

class TheHereticamongUs : public ScriptAPI::TimelineQuestBattle
{
public:
  TheHereticamongUs() : TimelineQuestBattle( 61, "TheHereticamongUs", { -876.f, 227.f, 12.f }, 1, 255 )
  { }
};

EXPOSE_SCRIPT( TheHereticamongUs );
