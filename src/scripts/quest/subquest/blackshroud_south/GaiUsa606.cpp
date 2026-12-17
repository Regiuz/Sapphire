#include "../SurveyQuest.h"

using namespace Sapphire;

// An Apple a Day
class GaiUsa606 : public ScriptAPI::SurveyQuest
{
public:
  GaiUsa606() : SurveyQuest( 66304, 1006236, 1006237,
    {
      { 2001969, &World::Quest::setUI8AL, 0, 32 },
      { 2001970, &World::Quest::setUI8CH, 4278319, 32 },
      { 2001971, &World::Quest::setUI8BH, 0, 32 },
      { 2001972, &World::Quest::setUI8CL, 4278320, 32 },
      { 2002269, &World::Quest::setUI8BL, 0, 32 },
      { 2001973, &World::Quest::setUI8DH, 4278321, 32 }
    }, &World::Quest::setUI8DL, 1006237 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa606 );
