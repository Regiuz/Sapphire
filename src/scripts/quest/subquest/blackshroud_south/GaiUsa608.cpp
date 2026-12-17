#include "../HuntQuest.h"

using namespace Sapphire;

// Wretched Hive of Villainy
class GaiUsa608 : public ScriptAPI::HuntQuest
{
public:
  GaiUsa608() : HuntQuest( 66306, 1000420, { { { 84, 52 }, { 87, 83 }, { 86, 172 } } }, 1 )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa608 );
