#include "../DeliveryQuest.h"

using namespace Sapphire;

// From Gridania, with Love
class GaiUsb714 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsb714() : DeliveryQuest( 66445, 1006406, 1006403, TurnIn::Trade )
  {
  }
};

EXPOSE_SCRIPT( GaiUsb714 );
