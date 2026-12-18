#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Fish in Hot Water
class ClsFsh201 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh201() : QuestRoute( 66648 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003516, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4955, 5 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh201 );
