#include "../DistributionQuest.h"

using namespace Sapphire;

// Meals for Miners
class GaiUsa901 : public ScriptAPI::DistributionQuest
{
public:
  GaiUsa901() : DistributionQuest( 66332, 1002804, 8, { 1006253, 1006254, 1006258 } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa901 );
