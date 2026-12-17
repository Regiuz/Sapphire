#include "../SampleQuest.h"

using namespace Sapphire;

// Shocking Discoveries
class GaiUsa910 : public ScriptAPI::SampleQuest
{
public:
  GaiUsa910() : SampleQuest( 66341, 1006261, 1006261, 2267, 1, 50, Delivery::ReplaceTool )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa910 );
