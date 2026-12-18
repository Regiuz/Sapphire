#include "../SastashaQuest.h"

class ManFst203 : public Sapphire::ScriptAPI::SastashaQuest
{
public:
  ManFst203() : SastashaQuest( 66211, Route::Direct )
  {
  }
};

EXPOSE_SCRIPT( ManFst203 );
