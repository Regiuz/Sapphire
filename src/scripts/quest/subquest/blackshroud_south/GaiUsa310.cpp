#include "../SurveyQuest.h"

using namespace Sapphire;

// Shadows of the Empire
class GaiUsa310 : public ScriptAPI::SurveyQuest
{
public:
  GaiUsa310() : SurveyQuest( 66278, 1000598, 1000598,
    {
      { 2001955, &World::Quest::setUI8AL, 4278617, 12 },
      { 2001956, &World::Quest::setUI8BH, 4279022, 12 }
    }, nullptr )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa310 );
