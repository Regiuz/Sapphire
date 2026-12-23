#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not Who They Seem
class BanSyl109 : public ScriptAPI::QuestRoute
{
public:
  BanSyl109() : QuestRoute( 66801 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::UseItem, 2003037 ).count( Counter::AH, 3, 1 ).spend( Counter::EH ).ambush( 9, { 4516174 } );
    step( 1, Trigger::UseItem, 2003038 ).count( Counter::AH, 3, 2 ).spend( Counter::EH ).ambush( 10, { 4516179 } );
    step( 1, Trigger::UseItem, 2003039 ).count( Counter::AH, 3, 3 ).spend( Counter::EH ).ambush( 11, { 4516181 } );
    step( 1, Trigger::UseItem, 1008302 ).count( Counter::AH, 3, 4 ).spend( Counter::EH ).ambush( 12, { 4516199 } );
    step( 1, Trigger::UseItem, 1008303 ).count( Counter::AH, 3, 5 ).spend( Counter::EH ).ambush( 13, { 4516201 } );
    step( 1, Trigger::UseItem, 1008304 ).count( Counter::AH, 3, 6 ).spend( Counter::EH ).ambush( 14, { 4516203 } );
    step( 1, Trigger::UseItem, 1008305 ).count( Counter::AH, 3, 7 ).spend( Counter::EH ).ambush( 15, { 4516206 } );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl109 );
