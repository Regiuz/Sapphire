#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Matter of Taste
class FesSum102 : public ScriptAPI::QuestRoute
{
public:
  FesSum102() : QuestRoute( 67661 )
  {
    step( 0, Trigger::Talk, 1015613, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1015613, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 10332, 1 } } );
  }
};

EXPOSE_SCRIPT( FesSum102 );
