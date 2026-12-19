#include "CompanyDuty.h"

class ComLim011 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComLim011() : CompanyDuty( 66667, 1003281, 1007625 ) {}
};

EXPOSE_SCRIPT( ComLim011 );
