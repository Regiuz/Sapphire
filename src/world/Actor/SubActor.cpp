#include "SubActor.h"
#include "Action/Action.h"

using namespace Sapphire::Entity;

void SubActor::update()
{
  auto pCast = pAction;
  if( pCast && pCast->update() && pAction == pCast )
    pAction.reset();
}

void SubActor::interrupt()
{
  auto pCast = std::move( pAction );
  if( pCast )
    pCast->interrupt();
}
