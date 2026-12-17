#include "../DeliveryQuest.h"

using namespace Sapphire;

// No Place Like Home
class GaiUsa811 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsa811() : DeliveryQuest( 66331, 1002800, 1002800, 2001995, 1 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa811 );
