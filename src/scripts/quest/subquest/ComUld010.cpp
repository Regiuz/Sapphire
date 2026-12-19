#include "CompanyDuty.h"

class ComUld010 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComUld010() : CompanyDuty( 66666, 1004576, 1006516 ) {}
};

EXPOSE_SCRIPT( ComUld010 );
