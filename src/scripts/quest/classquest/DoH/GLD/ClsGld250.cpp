#include "quest/QuestRoute.h"

using namespace Sapphire;

// Or Ever the Silver Cord Be Loosed
class ClsGld250 : public ScriptAPI::QuestRoute
{
public:
  ClsGld250() : QuestRoute( 66152 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5064, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsGld250 );
