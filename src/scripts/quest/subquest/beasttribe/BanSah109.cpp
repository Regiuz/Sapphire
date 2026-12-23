#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Crate-ful Response
class BanSah109 : public ScriptAPI::QuestRoute
{
public:
  BanSah109() : QuestRoute( 66923 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004002 ).interact( 2 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4664094 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004003 ).interact( 2 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4664095 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004004 ).interact( 2 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4664096 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004005 ).interact( 2 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4664097 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004006 ).interact( 2 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4664098 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1005946, { dialogue( 33 ), dialogue( 34, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629129, true );
    step( SeqFinish, Trigger::Talk, 1005938, { prompt( 35 ), rewards( 36 ) } );
  }
};

EXPOSE_SCRIPT( BanSah109 );
