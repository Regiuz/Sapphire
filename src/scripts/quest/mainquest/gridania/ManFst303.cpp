#include "../CompanyOath.h"

class ManFst303 : public Sapphire::ScriptAPI::CompanyOath
{
public:
  ManFst303() : CompanyOath( 66219, 1002394, 2 )
  {
  }
};

EXPOSE_SCRIPT( ManFst303 );
