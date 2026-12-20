#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Test of Technique
class ClsTan001 : public ScriptAPI::QuestRoute
{
public:
  ClsTan001() : QuestRoute( 65642 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000691, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4304, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsTan001 );
