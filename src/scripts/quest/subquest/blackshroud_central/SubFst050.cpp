#include "quest/subquest/HuntDeliveryQuest.h"

// Ruffled Feathers
class SubFst050 : public Sapphire::ScriptAPI::HuntDeliveryQuest
{
public:
  SubFst050() : HuntDeliveryQuest( 65692, 1000470, 1000470, 22, 6 )
  {
  }
};

EXPOSE_SCRIPT( SubFst050 );
