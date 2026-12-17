#include "../SampleQuest.h"

using namespace Sapphire;

// The Blood Price
class GaiUsa403 : public ScriptAPI::SampleQuest
{
public:
  GaiUsa403() : SampleQuest( 66281, 1000576, 1000576, 2264, 3, 25 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa403 );
