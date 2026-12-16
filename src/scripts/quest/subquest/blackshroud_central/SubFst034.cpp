#include "quest/subquest/HuntDeliveryQuest.h"

// Eggs over Queasy
class SubFst034 : public Sapphire::ScriptAPI::HuntDeliveryQuest
{
public:
  SubFst034() : HuntDeliveryQuest( 65664, 1000421, 1000449, 43, 8 )
  {
  }
};

EXPOSE_SCRIPT( SubFst034 );
