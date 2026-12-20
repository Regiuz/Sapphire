#include "TimelineQuestBattle.h"

using namespace Sapphire;

class IntheEyesofGodsandMen : public ScriptAPI::TimelineQuestBattle
{
public:
  IntheEyesofGodsandMen() : TimelineQuestBattle( 60, "IntheEyesofGodsandMen", { 459.f, 303.f, -267.f }, 3, 255 )
  { }
};

EXPOSE_SCRIPT( IntheEyesofGodsandMen );
