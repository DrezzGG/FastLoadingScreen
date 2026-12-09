
#include <mod/amlmod.h>
#include <mod/logger.h>

#include <cstdarg>
#include <cstdio>

static FILE* gLogFile = nullptr;

static void FileLog(const char* format, ...)
{
    if (!gLogFile) return;

    va_list args;
    va_start(args, format);
    vfprintf(gLogFile, format, args);
    va_end(args);

    fputc('\n', gLogFile);
    fflush(gLogFile);
}

MYMOD(
    net.drezz.fastloadingscreen,
    FastLoadingScreen,
    0.1.1,
    DrezzGG
)

ON_MOD_LOAD()
{
    logger->SetTag("FastLoadingScreen");

    gLogFile = fopen(
        "/storage/emulated/0/Android_unprotected/FastLoadingScreen.txt",
        "a"
    );

    if (gLogFile)
    {
        FileLog("================================");
        FileLog("FastLoadingScreen diagnostic");
        FileLog("Version: 0.1.1");
        logger->Info("Diagnostic TXT opened");
    }
    else
    {
        logger->Error("Cannot create diagnostic TXT");
    }

    uintptr_t game = aml->GetLib("libGTASA.so");
    void* handle = aml->GetLibHandle("libGTASA.so");

    if (!game || !handle)
    {
        logger->Error("libGTASA.so not found");
        FileLog("ERROR: libGTASA.so not found");
        if (gLogFile) fclose(gLogFile);
        gLogFile = nullptr;
        return;
    }

    FileLog("libGTASA.so detected: %p", (void*)game);

    uintptr_t load = aml->GetSym(handle, "_ZN10CStreaming4LoadEv");
    uintptr_t loadAll = aml->GetSym(handle, "_ZN10CStreaming22LoadAllRequestedModelsEb");
    uintptr_t process = aml->GetSym(handle, "_ZN10CStreaming21ProcessLoadingChannelEi");

    FileLog("CStreaming::Load = %p", (void*)load);
    FileLog("LoadAllRequestedModels = %p", (void*)loadAll);
    FileLog("ProcessLoadingChannel = %p", (void*)process);

    FileLog("Load: %s", load ? "FOUND" : "NOT FOUND");
    FileLog("LoadAllRequestedModels: %s", loadAll ? "FOUND" : "NOT FOUND");
    FileLog("ProcessLoadingChannel: %s", process ? "FOUND" : "NOT FOUND");

    FileLog("Diagnostic completed");

    logger->Info("Symbol diagnostic completed");

    if (gLogFile)
    {
        fclose(gLogFile);
        gLogFile = nullptr;
    }
}
