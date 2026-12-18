#include "quest/QuestRoute.h"

using namespace Sapphire;

// Scratch it Rich
class SubGsc103 : public ScriptAPI::QuestRoute
{
public:
  SubGsc103() : QuestRoute( 66024 )
  {
    step( 0, Trigger::Talk, 1010445, { rewards( 0 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc103 );
