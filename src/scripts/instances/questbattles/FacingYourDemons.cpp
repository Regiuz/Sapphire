#include "TimelineQuestBattle.h"
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class FacingYourDemons : public ScriptAPI::TimelineQuestBattle
{
public:
  FacingYourDemons() : TimelineQuestBattle( 43, "FacingYourDemons", { -200.535f, 14.654f, -738.555f }, 5, 255 )
  { }

  void onInit( QuestBattle& instance ) override
  {
    TimelineQuestBattle::onInit( instance );

  }

};

EXPOSE_SCRIPT( FacingYourDemons );