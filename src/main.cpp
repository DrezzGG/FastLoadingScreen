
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

    uint8_t newA = *reinterpret_cast<uint8_t*>(patchA);
    uint8_t newB = *reinterpret_cast<uint8_t*>(patchB);

    if (newA != targetIterations ||
        newB != targetIterations)
    {
        WriteLog(
            "ERROR: patch verification failed: %u %u",
            newA,
            newB
        );
        return;
    }

    gPatchApplied = true;

    WriteLog(
        "SUCCESS: LoadAllRequestedModels iterations=%u",
        newA
    );

    logger->Info("FastLoadingScreen v0.3.0 applied");
}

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
