#include "../DeliveryQuest.h"

using namespace Sapphire;

// No News Is Good News
class GaiUsa805 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsa805() : DeliveryQuest( 66325, 1002779, 1006371, TurnIn::Trade )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa805 );
