#include "FateDelivery.h"

using namespace Sapphire;

// A Killer Strategy
class BanSah101 : public ScriptAPI::FateDelivery
{
public:
  BanSah101() : FateDelivery( 66915, 1005938 ) {}
};

EXPOSE_SCRIPT( BanSah101 );
