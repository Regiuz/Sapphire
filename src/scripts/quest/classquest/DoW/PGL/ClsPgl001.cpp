#include "quest/QuestRoute.h"

using namespace Sapphire;

// So You Want to Be a Pugilist
class ClsPgl001 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl001() : QuestRoute( 65714 )
  {
    step( 0, Trigger::Talk, 1001286, { prompt( 0 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl001 );
