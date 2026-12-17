#include "../SampleQuest.h"

using namespace Sapphire;

// Digging in the Dark
class GaiUsa902 : public ScriptAPI::SampleQuest
{
public:
  GaiUsa902() : SampleQuest( 66333, 1006258, 1006258, 2266, 2 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa902 );
