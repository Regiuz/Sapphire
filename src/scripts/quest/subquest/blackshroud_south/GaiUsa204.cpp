#include "../MarkedHuntQuest.h"

using namespace Sapphire;

// Cloven-hoofed Horrors
class GaiUsa204 : public ScriptAPI::MarkedHuntQuest
{
public:
  GaiUsa204() : MarkedHuntQuest( 66263, 1000594, 2187, 1992, TurnIn::Talk )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa204 );
