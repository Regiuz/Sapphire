#include "quest/QuestRoute.h"

using namespace Sapphire;

// So You Want to Be a Marauder
class ClsExc001 : public ScriptAPI::QuestRoute
{
public:
  ClsExc001() : QuestRoute( 65715 )
  {
    step( 0, Trigger::Talk, 1000926, { prompt( 0 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc001 );
