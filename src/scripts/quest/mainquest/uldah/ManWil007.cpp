#include "quest/QuestRoute.h"

using namespace Sapphire;

// Duty, Honor, Country
class ManWil007 : public ScriptAPI::QuestRoute
{
public:
  ManWil007() : QuestRoute( 66087 )
  {
    step( 0, Trigger::Talk, 1001353, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 2 ) } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1004005, { prompt( 3 ) } ).travel( 210, 4087066, true );
    step( 1, Trigger::Talk, 1004002, { prompt( 4 ), dialogue( 5 ) } ).travel( 131, 4107979 ).count( Counter::AH, 1 );
    step( 2, Trigger::Talk, 2001427, { prompt( 8 ) } ).interact( 13 ).challenge( 38 );
    step( 3, Trigger::Territory, 141, { dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1004005, { prompt( 11 ) } ).travel( 210, 4087066, true );
    step( SeqFinish, Trigger::Talk, 1004003, { rewards( 12 ), dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ManWil007 );
