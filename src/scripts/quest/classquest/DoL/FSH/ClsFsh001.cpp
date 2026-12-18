#include "quest/QuestRoute.h"

using namespace Sapphire;

// So You Want to Be a Fisher
class ClsFsh001 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh001() : QuestRoute( 66670 )
  {
    step( 0, Trigger::Talk, 1000859, { prompt( 0 ) } );
  }
};

EXPOSE_SCRIPT( ClsFsh001 );
