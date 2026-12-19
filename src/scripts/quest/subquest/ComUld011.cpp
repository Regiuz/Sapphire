#include "CompanyDuty.h"

class ComUld011 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComUld011() : CompanyDuty( 66669, 1004576, 1007625 ) {}
};

EXPOSE_SCRIPT( ComUld011 );
