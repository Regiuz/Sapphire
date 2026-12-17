#include "CompanyChocobo.h"

class SubWil160 : public Sapphire::ScriptAPI::CompanyChocobo
{
public:
  SubWil160() : CompanyChocobo( 66238, 3, 1004576, 1001978, 1006003, 6019 )
  {
  }
};

EXPOSE_SCRIPT( SubWil160 );
