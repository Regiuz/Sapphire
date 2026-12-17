#include "../DistributionQuest.h"

using namespace Sapphire;

// A Welcome Overstayed
class GaiUsa810 : public ScriptAPI::DistributionQuest
{
public:
  GaiUsa810() : DistributionQuest( 66330, 1002800, 5, { 1006251 } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa810 );
