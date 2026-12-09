#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(
    net.drezz.fastloadingscreen,
    FastLoadingScreen,
    0.1.0,
    DrezzGG
)

ON_MOD_LOAD()
{
    logger->SetTag("FastLoadingScreen");

    logger->Info("[FastLoadingScreen] AML module loaded");
    logger->Info("[FastLoadingScreen] ARM32 experimental build");
}
