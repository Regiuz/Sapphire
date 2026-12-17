#include "../MarkedHuntQuest.h"

using namespace Sapphire;

// Doing the Dirty Work
class GaiUsa912 : public ScriptAPI::MarkedHuntQuest
{
public:
  GaiUsa912() : MarkedHuntQuest( 66343, 1006261, 2193, 2057, TurnIn::Trade )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa912 );
