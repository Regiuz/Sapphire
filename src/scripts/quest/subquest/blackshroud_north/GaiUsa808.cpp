#include "../FieldItemQuest.h"

using namespace Sapphire;

// Cleaning House
class GaiUsa808 : public ScriptAPI::FieldItemQuest
{
public:
  GaiUsa808() : FieldItemQuest( 66328, 1002804, { { 2001993 }, { 2001994 } } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa808 );
