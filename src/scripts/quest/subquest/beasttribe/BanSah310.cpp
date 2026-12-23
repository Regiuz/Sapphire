#include "FateDelivery.h"

using namespace Sapphire;

// Removing the Stain
class BanSah310 : public ScriptAPI::FateDelivery
{
public:
  BanSah310() : FateDelivery( 66945, 1005940 ) {}
};

EXPOSE_SCRIPT( BanSah310 );
