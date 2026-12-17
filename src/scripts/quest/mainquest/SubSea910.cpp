#include "CompanyChocobo.h"

class SubSea910 : public Sapphire::ScriptAPI::CompanyChocobo
{
public:
  SubSea910() : CompanyChocobo( 66237, 1, 1003281, 1001027, 1006002, 6017 )
  {
  }
};

EXPOSE_SCRIPT( SubSea910 );
