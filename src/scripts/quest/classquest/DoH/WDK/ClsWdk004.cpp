#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Lance's Lesson
class ClsWdk004 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk004() : QuestRoute( 65678 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 1827, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsWdk004 );
