#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Beast of Brewer's Beacon
class SubSea922 : public ScriptAPI::QuestRoute
{
public:
  SubSea922() : QuestRoute( 66966 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000856, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1000856, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 4924, 1 } } );
    step( SeqFinish, Trigger::Talk, 1000856, { prompt( 6 ), rewards( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 7693, 1 } } );
  }
};

EXPOSE_SCRIPT( SubSea922 );
