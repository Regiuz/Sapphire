#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dissension in the Ranks
class ClsTan009 : public ScriptAPI::QuestRoute
{
public:
  ClsTan009() : QuestRoute( 65601 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000691, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3651, 1, true }, { 2270, 1, true }, { 4360, 1, true } }, true );
    step( 2, Trigger::Talk, 1000179, { prompt( 4 ), dialogue( 5 ) } ).count( Counter::AL, 1 ).deliver( { { 3651, 1, true } } );
    step( 2, Trigger::Talk, 1000371, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::BH, 1 ).deliver( { { 2270, 1, true } } );
    step( 2, Trigger::Talk, 1003675, { prompt( 8 ), dialogue( 9 ) } ).count( Counter::BL, 1 ).deliver( { { 4360, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000691, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( ClsTan009 );
