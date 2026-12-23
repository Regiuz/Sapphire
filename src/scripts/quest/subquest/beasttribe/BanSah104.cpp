#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Taste for Paste
class BanSah104 : public ScriptAPI::QuestRoute
{
public:
  BanSah104() : QuestRoute( 66918 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003897 ).interact( 2 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4634880 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003898 ).interact( 2 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4634881 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003899 ).interact( 2 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4634882 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003900 ).interact( 2 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4634883 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003901 ).interact( 2 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4634884 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1005938, { prompt( 23 ), rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( BanSah104 );
