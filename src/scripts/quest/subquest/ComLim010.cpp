#include "CompanyDuty.h"

class ComLim010 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComLim010() : CompanyDuty( 66664, 1003281, 1006516 ) {}
};

EXPOSE_SCRIPT( ComLim010 );
