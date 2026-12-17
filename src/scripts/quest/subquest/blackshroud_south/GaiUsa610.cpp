#include "../DeliveryQuest.h"

using namespace Sapphire;

// The Marvelous Mun-Tuy Bean
class GaiUsa610 : public ScriptAPI::DeliveryQuest
{
public:
  GaiUsa610() : DeliveryQuest( 66308, 1006238, 1000340, TurnIn::Talk )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa610 );
