#include "quest/QuestRoute.h"

using namespace Sapphire;

// First Contact
class GaiUsa101 : public ScriptAPI::QuestRoute
{
  static constexpr uint32_t Komuxio = 1000580;
  static constexpr uint32_t Dance = 11;

public:
  GaiUsa101() : QuestRoute( 66251 )
  {
    constexpr auto cutscene = FADE_OUT | CONDITION_CUTSCENE | HIDE_UI;
    step( Seq0, Trigger::Talk, 1000540, { prompt( 0 ), dialogue( 90, cutscene ) } ).give( Counter::BH, 1 );

    // GetEventItems reads milkroot from BH and the letter from BL all the
    // way through the final trade. QuestRoute resets counters on each step.
    step( Seq1, Trigger::Talk, 1006188, { dialogue( 2 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( Seq2, Trigger::Talk, Komuxio, { dialogue( 3 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( Seq3, Trigger::Talk, Komuxio, { dialogue( 4 ) } ).withoutProgress();
    step( Seq3, Trigger::Emote, Komuxio, { dialogue( 5 ) } ).when( Dance ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( Seq3, Trigger::Emote, Komuxio, { dialogue( 6 ) } ).withoutProgress();

    // Scene 7 returns no arguments on cancel. Keep both items until the
    // reward in scene 9 is confirmed so the trade can be retried on login.
    step( SeqFinish, Trigger::Talk, Komuxio, { prompt( 7 ), dialogue( 8 ), rewards( 9, cutscene ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa101 );
