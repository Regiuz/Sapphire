#include "quest/subquest/HuntDeliveryQuest.h"

// Extending Fences
class SubFst051 : public Sapphire::ScriptAPI::HuntDeliveryQuest
{
public:
  SubFst051() : HuntDeliveryQuest( 65693, 1000471, 1000471, 10, 6 )
  {
  }
};

EXPOSE_SCRIPT( SubFst051 );
