#include "quest/QuestRoute.h"

using namespace Sapphire;

// Need to Breed
class SubSea108 : public ScriptAPI::QuestRoute
{
public:
  SubSea108() : QuestRoute( 65941 )
  {
    step( 0, Trigger::Talk, 1003244, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001265 )
      .interact( 32 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 3929524, 3929555 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001266 )
      .interact( 32 )
      .count( Counter::AH, 3, 2 )
      .ambush( 3, { 3929528, 3929560 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001267 )
      .interact( 32 )
      .count( Counter::AH, 3, 3 )
      .ambush( 5, { 3929529, 3929563 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001268 )
      .interact( 32 )
      .count( Counter::AH, 3, 4 )
      .ambush( 7, { 3929531, 3929569 } )
      .give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003244, { prompt( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( SubSea108 );
