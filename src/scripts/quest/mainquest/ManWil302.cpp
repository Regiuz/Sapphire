#include "CompanyRecruitment.h"

class ManWil302 : public Sapphire::ScriptAPI::CompanyRecruitment
{
public:
  ManWil302() : CompanyRecruitment( 66218, 1004883, 1002391, 1004887, 47, 18 )
  {
  }
};

EXPOSE_SCRIPT( ManWil302 );
