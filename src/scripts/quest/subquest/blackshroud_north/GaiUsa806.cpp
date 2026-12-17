#include "../FieldItemQuest.h"

using namespace Sapphire;

// Save the Trees
class GaiUsa806 : public ScriptAPI::FieldItemQuest
{
public:
  GaiUsa806() : FieldItemQuest( 66326, 1006248,
    { { 2001990, 4286256 }, { 2001991, 4286261 }, { 2001992, 4286265 } } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa806 );
