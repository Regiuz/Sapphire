#include "CompanyDuty.h"

class ComGrd011 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComGrd011() : CompanyDuty( 66668, 1000168, 1007625 ) {}
};

EXPOSE_SCRIPT( ComGrd011 );
