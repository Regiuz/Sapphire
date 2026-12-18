#include "quest/QuestRoute.h"

using namespace Sapphire;

// 紅蓮祭の黒き疾風
class FesSum203 : public ScriptAPI::QuestRoute
{
public:
  FesSum203() : QuestRoute( 67674 )
  {
    step( 0, Trigger::Talk, 1017211, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1017219, { prompt( 2 ), dialogue( 3 ) } ).deliver( { { 15425, 3 } } );
    step( 2, Trigger::Talk, 1017220, { prompt( 5 ), dialogue( 6 ) } )
      .count( Counter::AL, 3, 1 )
      .deliver( { { 15425, 3 } } );
    step( 2, Trigger::Talk, 1017223, { prompt( 8 ), dialogue( 9 ) } )
      .count( Counter::AL, 3, 2 )
      .deliver( { { 15425, 3 } } );
    step( 2, Trigger::Talk, 1017226, { prompt( 11 ), dialogue( 12 ) } )
      .count( Counter::AL, 3, 3 )
      .deliver( { { 15425, 3 } } );
    step( 3, Trigger::Talk, 1017221, { prompt( 14 ), dialogue( 15 ) } )
      .count( Counter::AL, 3, 1 )
      .deliver( { { 15425, 3 } } );
    step( 3, Trigger::Talk, 1017224, { prompt( 17 ), dialogue( 18 ) } )
      .count( Counter::AL, 3, 2 )
      .deliver( { { 15425, 3 } } );
    step( 3, Trigger::Talk, 1017227, { prompt( 20 ), dialogue( 21 ) } )
      .count( Counter::AL, 3, 3 )
      .deliver( { { 15425, 3 } } );
    step( 4, Trigger::Talk, 1017222, { prompt( 23 ), dialogue( 24 ) } )
      .count( Counter::AL, 3, 1 )
      .deliver( { { 15425, 3 } } );
    step( 4, Trigger::Talk, 1017225, { prompt( 26 ), dialogue( 27 ) } )
      .count( Counter::AL, 3, 2 )
      .deliver( { { 15425, 3 } } );
    step( 4, Trigger::Talk, 1017228, { prompt( 29 ), dialogue( 30 ) } )
      .count( Counter::AL, 3, 3 )
      .deliver( { { 15425, 3 } } );
    step( SeqFinish, Trigger::Talk, 1017201, { rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( FesSum203 );
