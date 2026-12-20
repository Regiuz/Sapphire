#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Alembic
class ClsAlc021 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc021() : QuestRoute( 66113 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5487, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsAlc021 );
