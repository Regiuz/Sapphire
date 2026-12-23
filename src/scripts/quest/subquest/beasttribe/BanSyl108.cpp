#include "FateDelivery.h"

using namespace Sapphire;

// The Magitek Menace
class BanSyl108 : public ScriptAPI::FateDelivery
{
public:
  BanSyl108() : FateDelivery( 66800, 1005561 ) {}
};

EXPOSE_SCRIPT( BanSyl108 );
