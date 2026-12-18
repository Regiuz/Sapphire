#include "TimelineQuestBattle.h"
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class SinkingDoesmaga : public ScriptAPI::TimelineQuestBattle
{
public:
  SinkingDoesmaga() : TimelineQuestBattle( 53, "SinkingDoesmaga", { 8.529f, 16.347f, -0.921f }, 7, 8 )
  { }

  void onInit( QuestBattle& instance ) override
  {
    TimelineQuestBattle::onInit( instance );

  }

};

EXPOSE_SCRIPT( SinkingDoesmaga );