#include "../DeliveryQuest.h"

using namespace Sapphire;

// Potable Perils
class GaiUsa804 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsa804() : DeliveryQuest( 66324, 1006245, 1002804, 2001989, 3 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa804 );
