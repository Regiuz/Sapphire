#include "quest/QuestRoute.h"

using namespace Sapphire;

// Objectively Speaking
class ClsGld150 : public ScriptAPI::QuestRoute
{
public:
  ClsGld150() : QuestRoute( 66150 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 4204, 1 }, { 4309, 1 } }, true );
    step( 2, Trigger::Talk, 1004097, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 4204, 1 }, { 4309, 1 } } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld150 );
