#include "../FieldItemQuest.h"

using namespace Sapphire;

// A Bumper Crop
class GaiUsa607 : public ScriptAPI::FieldItemQuest
{
public:
  GaiUsa607() : FieldItemQuest( 66305, 1006237, 1001186, { { 2002278 } }, TurnIn::Trade )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa607 );
