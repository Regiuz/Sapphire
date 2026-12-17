#include "../InterviewQuest.h"

using namespace Sapphire;

// Forest Law
class GaiUsa605 : public ScriptAPI::InterviewQuest
{
public:
  GaiUsa605() : InterviewQuest( 66303, 1000331, 1006235 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa605 );
