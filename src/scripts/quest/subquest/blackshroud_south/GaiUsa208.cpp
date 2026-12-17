#include "../SurveyQuest.h"

using namespace Sapphire;

// Potsherds for Posterity
class GaiUsa208 : public ScriptAPI::SurveyQuest
{
public:
  GaiUsa208() : SurveyQuest( 66267, 1000439, 1000439,
    {
      { 2000727, &World::Quest::setUI8AL },
      { 2000728, &World::Quest::setUI8BH },
      { 2000729, &World::Quest::setUI8BL },
      { 2001184, &World::Quest::setUI8CH },
      { 2001185, &World::Quest::setUI8CL },
      { 2001186, &World::Quest::setUI8DH },
      { 2001187, &World::Quest::setUI8DL },
      { 2001188, &World::Quest::setUI8EH }
    }, &World::Quest::setUI8EL )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa208 );
