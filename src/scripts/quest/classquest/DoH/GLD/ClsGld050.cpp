#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gorgets Rising
class ClsGld050 : public ScriptAPI::QuestRoute
{
public:
  ClsGld050() : QuestRoute( 66147 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4305, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsGld050 );
