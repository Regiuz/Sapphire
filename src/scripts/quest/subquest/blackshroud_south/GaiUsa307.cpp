#include "../InterviewQuest.h"

using namespace Sapphire;

// Enemy Mine
class GaiUsa307 : public ScriptAPI::InterviewQuest
{
public:
  GaiUsa307() : InterviewQuest( 66275, 1000598, 1006197, 1006198 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa307 );
