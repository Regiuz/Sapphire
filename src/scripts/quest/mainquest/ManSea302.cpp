#include "CompanyRecruitment.h"

class ManSea302 : public Sapphire::ScriptAPI::CompanyRecruitment
{
public:
  ManSea302() : CompanyRecruitment( 66217, 1004885, 1002388, 1004888, 48, 20 )
  {
  }
};

EXPOSE_SCRIPT( ManSea302 );
