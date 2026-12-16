#include "quest/subquest/HuntDeliveryQuest.h"

// Drink Your Beans, Dear
class SubFst023 : public Sapphire::ScriptAPI::HuntDeliveryQuest
{
public:
  SubFst023() : HuntDeliveryQuest( 65634, 1000656, 1000656, 32, 4 )
  {
  }
};

EXPOSE_SCRIPT( SubFst023 );
