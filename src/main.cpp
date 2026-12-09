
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

    logger->Info("FastLoadingScreen diagnostic started");

    uintptr_t game = aml->GetLib("libGTASA.so");
    void* handle = aml->GetLibHandle("libGTASA.so");

    if (!game || !handle)
    {
        logger->Error("libGTASA.so not found");
        return;
    }

    logger->Info("libGTASA.so detected: %p", (void*)game);

    uintptr_t load = aml->GetSym(
        handle,
        "_ZN10CStreaming4LoadEv"
    );

    uintptr_t loadAll = aml->GetSym(
        handle,
        "_ZN10CStreaming22LoadAllRequestedModelsEb"
    );

    uintptr_t process = aml->GetSym(
        handle,
        "_ZN10CStreaming21ProcessLoadingChannelEi"
    );

    logger->Info("CStreaming::Load = %p", (void*)load);
    logger->Info("LoadAllRequestedModels = %p", (void*)loadAll);
    logger->Info("ProcessLoadingChannel = %p", (void*)process);

    logger->Info("Symbol diagnostic completed");
}
