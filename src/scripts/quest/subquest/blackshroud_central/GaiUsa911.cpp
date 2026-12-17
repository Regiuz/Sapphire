#include "../SurveyQuest.h"

using namespace Sapphire;

// In Too Deep
class GaiUsa911 : public ScriptAPI::SurveyQuest
{
public:
  GaiUsa911() : SurveyQuest( 66342, 1006262, 1006262,
    {
      { 2002003, &World::Quest::setUI8AL },
      { 2002004, &World::Quest::setUI8BH },
      { 2002005, &World::Quest::setUI8BL }
    }, &World::Quest::setUI8CH )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa911 );
