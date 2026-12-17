#include "../TwoSiteQuest.h"

// A Clear Sign
class SubFst043 : public Sapphire::ScriptAPI::TwoSiteQuest
{
public:
  SubFst043() : TwoSiteQuest( 65735, 1000172, 1000627, 16, { 2000143 }, { 2000144 } )
  {
  }
};

EXPOSE_SCRIPT( SubFst043 );
