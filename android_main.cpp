#include <android/native_activity.h>
#include <android/log.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
#include "generated.h"
}

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MKDD_RECOMP", __VA_ARGS__)

static CPUState g_cpu;
static uint8_t* g_mem = nullptr;

static void onStart(ANativeActivity* activity) {
    LOGI("Iniciando MKDD Recomp en ARM64...");
    if (!g_mem) {
        g_mem = (uint8_t*)calloc(1, 24 * 1024 * 1024); // 24MB RAM GameCube
        memset(&g_cpu, 0, sizeof(CPUState));
        g_cpu.mem = g_mem;
        g_cpu.pc = 0x80003100; // Punto de entrada estándar de main.dol
    }
    // Ejecuta un lote inicial de bloques recompilados
    int res = dolrecomp_run_blocks(&g_cpu, 1000);
    LOGI("Ejecucion inicial finalizada. Estado=%d, PC=0x%08X", res, g_cpu.pc);
}

extern "C" JNIEXPORT void ANativeActivity_onCreate(
    ANativeActivity* activity, void* savedState, size_t savedStateSize) {
    activity->callbacks->onStart = onStart;
}
