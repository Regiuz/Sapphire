#include "../SastashaQuest.h"

class ManSea203 : public Sapphire::ScriptAPI::SastashaQuest
{
public:
  ManSea203() : SastashaQuest( 65781, Route::ViaAdventurer )
  {
  }
};

EXPOSE_SCRIPT( ManSea203 );
