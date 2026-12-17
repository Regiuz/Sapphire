#include "../DeliveryQuest.h"

using namespace Sapphire;

// Inquire at the Spire
class GaiUsb712 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsb712() : DeliveryQuest( 66443, 1006405, 1006406, TurnIn::Talk )
  {
  }
};

EXPOSE_SCRIPT( GaiUsb712 );
