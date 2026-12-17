#include "../SampleQuest.h"

using namespace Sapphire;

// Pumiceous Pursuits
class GaiUsa807 : public ScriptAPI::SampleQuest
{
public:
  GaiUsa807() : SampleQuest( 66327, 1006248, 1006685, 2265, 1 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa807 );
