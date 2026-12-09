
#include <mod/amlmod.h>
#include <mod/logger.h>

#include <cstdio>
#include <cstdint>
#include <time.h>

using LoadFn = bool (*)();

static LoadFn originalLoad = nullptr;
static unsigned int loadCalls = 0;
static unsigned long long totalUs = 0;
static unsigned long long maxUs = 0;

static void WriteLog(const char* message,
                     unsigned long long a = 0,
                     unsigned long long b = 0,
                     unsigned long long c = 0)
{
    FILE* f = fopen(
        "/storage/emulated/0/Android_unprotected/FastLoadingScreen.txt",
        "a"
    );

    if (!f) return;

    fprintf(f, message, a, b, c);
    fprintf(f, "\n");
    fclose(f);
}

static bool Hook_Load()
{
    struct timespec start{}, end{};

    clock_gettime(CLOCK_MONOTONIC, &start);

    bool result = originalLoad();

    clock_gettime(CLOCK_MONOTONIC, &end);

    unsigned long long elapsed =
        (end.tv_sec - start.tv_sec) * 1000000ULL +
        (end.tv_nsec - start.tv_nsec) / 1000ULL;

    loadCalls++;
    totalUs += elapsed;

    if (elapsed > maxUs)
        maxUs = elapsed;

    if (loadCalls % 120 == 0)
    {
        WriteLog(
            "PROFILE Load calls=%llu total_us=%llu max_us=%llu",
            loadCalls,
            totalUs,
            maxUs
        );
    }

    return result;
}

MYMOD(
    net.drezz.fastloadingscreen,
    FastLoadingScreen,
    0.2.0,
    DrezzGG
)

ON_MOD_LOAD()
{
    logger->SetTag("FastLoadingScreen");

    uintptr_t game = aml->GetLib("libGTASA.so");
    void* handle = aml->GetLibHandle("libGTASA.so");

    if (!game || !handle)
    {
        WriteLog("ERROR: libGTASA.so not found");
        return;
    }

    uintptr_t load = aml->GetSym(
        handle,
        "_ZN10CStreaming4LoadEv"
    );

    if (!load)
    {
        WriteLog("ERROR: CStreaming::Load not found");
        return;
    }

    bool hooked = aml->Hook(
        (void*)load,
        (void*)Hook_Load,
        (void**)&originalLoad
    );

    if (hooked && originalLoad)
    {
        WriteLog("SUCCESS: CStreaming::Load hook installed");
        logger->Info("Streaming profiler active");
    }
    else
    {
        WriteLog("ERROR: CStreaming::Load hook failed");
        logger->Error("Streaming profiler hook failed");
    }
}
