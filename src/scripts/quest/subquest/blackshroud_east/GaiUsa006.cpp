#include "../FieldItemQuest.h"

using namespace Sapphire;

// Meat of the Matter
class GaiUsa006 : public ScriptAPI::FieldItemQuest
{
public:
  GaiUsa006() : FieldItemQuest( 66248, 1000615, 1000615, { { 2000720 }, { 2000721 }, { 2000722 } }, TurnIn::Talk )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa006 );
