#include "CompanyChocobo.h"

class SubFst120 : public Sapphire::ScriptAPI::CompanyChocobo
{
public:
  SubFst120() : CompanyChocobo( 66236, 2, 1000168, 1000136, 1006001, 6018 )
  {
  }
};

EXPOSE_SCRIPT( SubFst120 );
