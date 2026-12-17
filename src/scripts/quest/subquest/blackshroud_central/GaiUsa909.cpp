#include "../HuntQuest.h"

using namespace Sapphire;

// Fungal Frolic
class GaiUsa909 : public ScriptAPI::HuntQuest
{
public:
  GaiUsa909() : HuntQuest( 66340, 1006261, { { { 48, 48 } } }, 5, TurnIn::Trade )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa909 );
