#include "FateDelivery.h"

using namespace Sapphire;

// Wrath of the Roundsman
class BanKob309 : public ScriptAPI::FateDelivery
{
public:
  BanKob309() : FateDelivery( 66908, 1005930 ) {}
};

EXPOSE_SCRIPT( BanKob309 );
