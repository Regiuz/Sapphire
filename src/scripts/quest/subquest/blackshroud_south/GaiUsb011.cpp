#include "../SurveyQuest.h"

using namespace Sapphire;

// A Burning Request
class GaiUsb011 : public ScriptAPI::SurveyQuest
{
public:
  GaiUsb011() : SurveyQuest( 66354, 1002762, 1002762,
    {
      { 2002040, &World::Quest::setUI8AL, 0, 3 },
      { 2002041, &World::Quest::setUI8BH, 4334614, 3 },
      { 2002042, &World::Quest::setUI8BL, 4334617, 3 }
    }, &World::Quest::setUI8CH )
  {
  }
};

EXPOSE_SCRIPT( GaiUsb011 );
