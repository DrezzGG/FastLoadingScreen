
#include <mod/amlmod.h>
#include <mod/logger.h>

#include <cstdint>
#include <cstdio>

static bool gPatchApplied = false;

static void WriteLog(const char* message,
                     unsigned int a = 0,
                     unsigned int b = 0,
                     unsigned int c = 0)
{
    FILE* f = fopen(
        "/storage/emulated/0/Android_unprotected/FastLoadingScreen.txt",
        "a"
    );

    if (!f) return;

    fprintf(f, message, a, b, c);
    fputc('\n', f);
    fclose(f);
}

MYMOD(
    net.drezz.fastloadingscreen,
    FastLoadingScreen,
    0.3.0,
    DrezzGG
)

ON_MOD_LOAD()
{
    logger->SetTag("FastLoadingScreen");

    if (gPatchApplied)
        return;

    uintptr_t game = aml->GetLib("libGTASA.so");

    if (!game)
    {
        WriteLog("ERROR: libGTASA.so not found");
        return;
    }

    const uint32_t signature =
        *reinterpret_cast<uint32_t*>(game + 0x202020);

    if (signature != 0xE8BDB001)
    {
        WriteLog(
            "ERROR: unsupported game signature: 0x%08X",
            signature
        );
        return;
    }

    constexpr uint8_t targetIterations = 40;

    uintptr_t patchA = game + 0x2D4662;
    uintptr_t patchB = game + 0x2D466E;

    uint8_t oldA = *reinterpret_cast<uint8_t*>(patchA);
    uint8_t oldB = *reinterpret_cast<uint8_t*>(patchB);

    WriteLog(
        "Before patch: byteA=%u byteB=%u",
        oldA,
        oldB
    );

    aml->Write8(patchA, targetIterations);
    aml->Write8(patchB, targetIterations);


#include <mod/amlmod.h>
#include <mod/logger.h>

#include <cstdio>
#include <cstdint>
#include <ctime>

using LoadFn = bool (*)();

static LoadFn originalLoad = nullptr;
static bool gHookInstalled = false;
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
    fputc('\n', f);
    fclose(f);
}

static bool Hook_Load()
{
    if (!originalLoad)
        return false;

    timespec start{}, end{};
    clock_gettime(CLOCK_MONOTONIC, &start);

    const bool result = originalLoad();

    clock_gettime(CLOCK_MONOTONIC, &end);

    const long long elapsedSigned =
        (end.tv_sec - start.tv_sec) * 1000000LL +
        (end.tv_nsec - start.tv_nsec) / 1000LL;

    const unsigned long long elapsed =
        elapsedSigned > 0
            ? static_cast<unsigned long long>(elapsedSigned)
            : 0ULL;

    ++loadCalls;
    totalUs += elapsed;

    if (elapsed > maxUs)
        maxUs = elapsed;

    if (loadCalls == 1 || loadCalls % 50 == 0)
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
    0.2.1,
    DrezzGG
)

ON_MOD_LOAD()
{
    logger->SetTag("FastLoadingScreen");

    if (gHookInstalled)
        return;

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
        WriteLog("ERROR: CStreaming::Load symbol not found");
        return;
    }

    const bool hooked = aml->Hook(
        reinterpret_cast<void*>(load),
        reinterpret_cast<void*>(Hook_Load),
        reinterpret_cast<void**>(&originalLoad)
    );

    if (!hooked || !originalLoad)
    {
        WriteLog("ERROR: CStreaming::Load hook failed");
        return;
    }

    gHookInstalled = true;

    WriteLog("SUCCESS: CStreaming::Load profiler hook installed");
    logger->Info("FastLoadingScreen v0.2.1 profiler active");
}

uct timespec start{}, end{};

    clock_gettime(CLOCK_MONOTONIC, &start);

    bool result = originalLoad();

    clock_gettime(CLOCK_MONOTONIC, &end);

    unsigned long long elapsed =
        (end.tv_sec - start.tv_sec) * 1000000ULL +
        (end.tv_nsec - start.tv_nsec) / 1000ULL;
