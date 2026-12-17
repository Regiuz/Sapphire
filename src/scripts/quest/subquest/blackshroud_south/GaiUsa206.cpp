#include "../HuntQuest.h"

using namespace Sapphire;

// No Guts, No Glory
class GaiUsa206 : public ScriptAPI::HuntQuest
{
public:
  GaiUsa206() : HuntQuest( 66265, 1000598, { { { 302, 234 } } }, 3 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa206 );
