#include "../AmbushGroupQuest.h"

using namespace Sapphire;

// Tit for Tat
class GaiUsb711 : public ScriptAPI::AmbushGroupQuest
{
public:
  GaiUsb711() : AmbushGroupQuest( 66442, 1006404, 2002133, Trigger::Wait, { 4293068, 4293071 } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsb711 );
