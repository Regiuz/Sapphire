#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Adventurer's Life for Me
class FesSum104 : public ScriptAPI::QuestRoute
{
public:
  FesSum104() : QuestRoute( 67663 )
  {
    step( 0, Trigger::Talk, 1015611, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1015611, { prompt( 2 ), dialogue( 3 ) } ).deliver( { { 10333, 7 } } );
    step( SeqFinish, Trigger::Talk, 1015630, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( FesSum104 );
