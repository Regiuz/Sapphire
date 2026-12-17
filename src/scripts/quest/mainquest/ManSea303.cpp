#include "CompanyOath.h"

class ManSea303 : public Sapphire::ScriptAPI::CompanyOath
{
public:
  ManSea303() : CompanyOath( 66220, 1002388, 1 )
  {
  }
};

EXPOSE_SCRIPT( ManSea303 );
