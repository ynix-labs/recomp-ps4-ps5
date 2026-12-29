#include "loader/nid_resolver.hpp"

namespace ps4::loader {

NidResolver::NidResolver() {
    register_fn("fJnpuVVBbKk", "libc", "_Znwm", "ps4::runtime::orbis::scec_operator_new");
    register_fn("hdm0YfMa7TQ", "libc", "_Znam", "ps4::runtime::orbis::scec_operator_new");
    register_fn("z+P+xCnWLBk", "libc", "_ZdlPv", "ps4::runtime::orbis::scec_free");
    register_fn("MLWl90SFWNE", "libc", "_ZdaPv", "ps4::runtime::orbis::scec_free");
    // libkernel
    register_fn("vNe1w4diLCs", "libkernel", "__tls_get_addr", "ps4::runtime::orbis::tls_get_addr",
                SdkProfile::OrbisPS4);
    register_fn("WslcK1FQcGI", "libkernel", "sceKernelIsNeoMode", "ps4::runtime::orbis::sceKernelIsNeoMode");
    register_fn("1jfX35I-0fM", "libkernel", "sceKernelUsleep", "ps4::runtime::orbis::sceKernelUsleep");
    register_fn("4J2s-R455z8", "libkernel", "sceKernelGetProcessTime", "ps4::runtime::orbis::sceKernelGetProcessTime");
    register_fn("Q-7V29K-1A2", "libkernel", "sceKernelClockGettime", "ps4::runtime::orbis::sceKernelClockGettime");
    register_fn("M-9W41L-3B4", "libkernel", "sceKernelGettimeofday", "ps4::runtime::orbis::sceKernelGettimeofday");
    register_fn("wu1l5-5P3Y4", "libkernel", "sceKernelOpen", "ps4::runtime::orbis::sceKernelOpen");
    register_fn("uX2B81m-7K4", "libkernel", "sceKernelRead", "ps4::runtime::orbis::sceKernelRead");
    register_fn("+r3rMFwItV4", "libkernel", "sceKernelPread", "ps4::runtime::orbis::sceKernelPread");
    register_fn("1-2P7+X4f9A", "libkernel", "sceKernelLseek", "ps4::runtime::orbis::sceKernelLseek");
    register_fn("3P2r90e-8M2", "libkernel", "sceKernelClose", "ps4::runtime::orbis::sceKernelClose");
    register_fn("6B3vW9x-2N1", "libkernel", "sceKernelWrite", "ps4::runtime::orbis::sceKernelWrite");
    register_fn("8D5xY1z-4P3", "libkernel", "sceKernelStat",  "ps4::runtime::orbis::sceKernelStat");
    register_fn("9E6yZ2a-5Q4", "libkernel", "sceKernelFstat", "ps4::runtime::orbis::sceKernelFstat");
    register_fn("wzvqT4Uqyg8", "libkernel", "sceKernelLoadStartModule",  "ps4::runtime::orbis::sceKernelLoadStartModule");
    register_fn("11f8+r-2M5Q", "libkernel", "sceKernelStopUnloadModule", "ps4::runtime::orbis::sceKernelStopUnloadModule");
    register_fn("LwG8g3niqwA", "libkernel", "sceKernelDlsym",            "ps4::runtime::orbis::sceKernelDlsym");
    register_fn("rTXw65q90w8", "libkernel", "sceKernelAllocateDirectMemory", "ps4::runtime::orbis::sceKernelAllocateDirectMemory");
    register_fn("L-Q315I-0fM", "libkernel", "sceKernelMapDirectMemory", "ps4::runtime::orbis::sceKernelMapDirectMemory");
    register_fn("2Tb92quprl0", "libkernel", "scePthreadCondInit", "ps4::runtime::orbis::scePthreadCondInit",
                SdkProfile::OrbisPS4);
    register_fn("7H0wR2-0P1M", "libkernel", "scePthreadMutexInit", "ps4::runtime::orbis::scePthreadMutexInit");
    register_fn("9F0xM3-2Q4N", "libkernel", "scePthreadMutexLock", "ps4::runtime::orbis::scePthreadMutexLock");
    register_fn("2K8nP5-4R6S", "libkernel", "scePthreadMutexUnlock", "ps4::runtime::orbis::scePthreadMutexUnlock");
    register_fn("5L1mQ7-6T8U", "libkernel", "scePthreadMutexDestroy", "ps4::runtime::orbis::scePthreadMutexDestroy");
    register_fn("1M4nR9-8V0W", "libkernel", "sceKernelCreateSema", "ps4::runtime::orbis::sceKernelCreateSema");
    register_fn("3N6oS1-0X2Y", "libkernel", "sceKernelWaitSema", "ps4::runtime::orbis::sceKernelWaitSema");
    register_fn("6P8qT3-2Z4A", "libkernel", "sceKernelSignalSema", "ps4::runtime::orbis::sceKernelSignalSema");
    register_fn("8Q0rU5-4B6C", "libkernel", "sceKernelDeleteSema", "ps4::runtime::orbis::sceKernelDeleteSema");
    register_fn("6U0sV7-6D8E", "libkernel", "scePthreadCreate", "ps4::runtime::orbis::scePthreadCreate");
    register_fn("4V2tW9-8F0G", "libkernel", "scePthreadJoin", "ps4::runtime::orbis::scePthreadJoin");
    register_fn("2W4uX1-0H2I", "libkernel", "scePthreadSelf", "ps4::runtime::orbis::scePthreadSelf");
    register_fn("k+AXQu2-oDM", "libkernel", "sceKernelMapNamedFlexibleMemory", "ps4::runtime::orbis::orbis_syscall");

    register_fn("F8bUHwAG284", "libkernel", "scePthreadMutexattrInit", "ps4::runtime::orbis::scePthreadMutexattrInit");
    register_fn("m5-2bsNfv7s", "libkernel", "scePthreadCondattrInit", "ps4::runtime::orbis::scePthreadCondattrInit");
    register_fn("waPcxYiR3WA", "libkernel", "scePthreadCondattrDestroy", "ps4::runtime::orbis::scePthreadCondattrDestroy");
    register_fn("-Wreprtu0Qs", "libkernel", "scePthreadAttrSetdetachstate",
                "ps4::runtime::orbis::scePthreadAttrSetdetachstate");
    register_fn("eXbUSpEaTsA", "libkernel", "scePthreadAttrSetinheritsched",
                "ps4::runtime::orbis::scePthreadAttrSetinheritsched");
    register_fn("3qxgM4ezETA", "libkernel", "scePthreadAttrSetaffinity",
                "ps4::runtime::orbis::scePthreadAttrSetaffinity");
    register_fn("nsYoNRywwNg", "libkernel", "scePthreadAttrInit", "ps4::runtime::orbis::scePthreadAttrInit");
    register_fn("UTXzJbWhhTE", "libkernel", "scePthreadAttrSetstacksize", "ps4::runtime::orbis::scePthreadAttrSetstacksize");
    register_fn("DzES9hQF4f4", "libkernel", "scePthreadAttrSetschedparam", "ps4::runtime::orbis::scePthreadAttrSetschedparam",
                SdkProfile::OrbisPS4);
    register_fn("62KCwEMmzcM", "libkernel", "scePthreadAttrDestroy", "ps4::runtime::orbis::scePthreadAttrDestroy",
                SdkProfile::OrbisPS4);
    register_fn("smWEktiyyG0", "libkernel", "scePthreadMutexattrDestroy", "ps4::runtime::orbis::scePthreadMutexattrDestroy");
    register_fn("iMp8QpE+XO4", "libkernel", "scePthreadMutexattrSettype", "ps4::runtime::orbis::scePthreadMutexattrSettype");
    register_fn("gquEhBrS2iw", "libkernel", "scePthreadMutexattrGettype", "ps4::runtime::orbis::scePthreadMutexattrGettype");

    register_fn("1FGvU0i9saQ", "libkernel", "scePthreadMutexattrSetprotocol", "ps4::runtime::orbis::scePthreadMutexattrSetprotocol");
    register_fn("GoTmFeui+hQ", "libkernel", "scePthreadMutexattrGetprotocol", "ps4::runtime::orbis::scePthreadMutexattrGetprotocol");

    register_fn("GEnUkDZoUwY", "libkernel", "scePthreadSemInit", "ps4::runtime::orbis::scePthreadSemInit");
    register_fn("Vwc+L05e6oE", "libkernel", "scePthreadSemDestroy", "ps4::runtime::orbis::scePthreadSemDestroy");
    register_fn("C36iRE0F5sE", "libkernel", "scePthreadSemWait", "ps4::runtime::orbis::scePthreadSemWait");
    register_fn("H2a+IN9TP0E", "libkernel", "scePthreadSemTrywait", "ps4::runtime::orbis::scePthreadSemTrywait");
    register_fn("aishVAiFaYM", "libkernel", "scePthreadSemPost", "ps4::runtime::orbis::scePthreadSemPost");

    // libSceFios2
    register_fn("wAKZ-det+yo", "libSceFios2", "sceFiosInitialize", "ps4::runtime::orbis::sceFiosInitialize");
    register_fn("aKWnlLIobGA", "libSceFios2", "sceFiosIsInitialized", "ps4::runtime::orbis::sceFiosIsInitialized");
    register_fn("3HAgZPl1v+4", "libSceFios2", "sceFiosTerminate", "ps4::runtime::orbis::sceFiosTerminate");

    // libSceSysmodule
    register_fn("g8cM39EUZ6o", "libSceSysmodule", "sceSysmoduleLoadModule", "ps4::runtime::orbis::sceSysmoduleLoadModule");

    // libSceSystemService
    register_fn("fZo48un7LK4", "libSceSystemService", "sceSystemServiceParamGetInt",
                "ps4::runtime::orbis::sceSystemServiceParamGetInt");
    register_fn("I88KChlynSs", "libSceErrorDialog", "sceErrorDialogInitialize",
                "ps4::runtime::orbis::sceErrorDialogInitialize", SdkProfile::OrbisPS4);
    register_fn("0aR2aWmQal4", "libSceNpCommerce", "sceNpCommerceDialogInitialize",
                "ps4::runtime::orbis::sceNpCommerceDialogInitialize", SdkProfile::OrbisPS4);
    register_fn("uoUpLGNkygk", "libSceCommonDialog", "sceCommonDialogInitialize",
                "ps4::runtime::orbis::sceCommonDialogInitialize", SdkProfile::OrbisPS4);

    // libSceUserService
    register_fn("j3Y3-nK42rM", "libSceUserService", "sceUserServiceInitialize", "ps4::runtime::orbis::sceUserServiceInitialize");
    register_fn("fXj9x8V5s9M", "libSceUserService", "sceUserServiceGetInitialUser", "ps4::runtime::orbis::sceUserServiceGetInitialUser");

    // libSceSaveData
    register_fn("32H+E4mF7L0", "libSceSaveData", "sceSaveDataInitialize", "ps4::runtime::orbis::sceSaveDataInitialize");
    register_fn("0z45+7rK9N2", "libSceSaveData", "sceSaveDataMount",      "ps4::runtime::orbis::sceSaveDataMount");
    register_fn("B87+Z1pM3Q4", "libSceSaveData", "sceSaveDataUmount",     "ps4::runtime::orbis::sceSaveDataUmount");
    register_fn("C98+A2qN4R5", "libSceSaveData", "sceSaveDataDelete",     "ps4::runtime::orbis::sceSaveDataDelete");

    // libSceNet
    register_fn("N-4d75890w8", "libSceNet", "sceNetInit", "ps4::runtime::orbis::sceNetInit");

    // libSceVideoOut / libScePad / libSceAudioOut / libSceGnmDriver
    register_fn("Up36PTk687E", "libSceVideoOut", "sceVideoOutOpen", "ps4::runtime::orbis::sceVideoOutOpen");
    register_fn("HXzjK9yI30k", "libSceVideoOut", "sceVideoOutAddFlipEvent", "ps4::runtime::orbis::sceVideoOutAddFlipEvent",
                SdkProfile::OrbisPS4);
    register_fn("i6-sR91Wt-4", "libSceVideoOut", "sceVideoOutSetBufferAttribute",
                "ps4::runtime::orbis::sceVideoOutSetBufferAttribute", SdkProfile::OrbisPS4);
    register_fn("w3BY+tAE+SI", "libSceVideoOut", "sceVideoOutRegisterBuffers", "ps4::runtime::orbis::sceVideoOutRegisterBuffers");
    register_fn("U-6H+P4qY0U", "libSceVideoOut", "sceVideoOutSubmitFlip", "ps4::runtime::orbis::sceVideoOutSubmitFlip");
    register_fn("hv1luiJ5668", "libScePad", "scePadInit", "ps4::runtime::orbis::scePadInit");
    register_fn("xk0A3LN3V4c", "libScePad", "scePadOpen", "ps4::runtime::orbis::scePadOpen");
    register_fn("YndgVBQUzSI", "libScePad", "scePadReadState", "ps4::runtime::orbis::scePadReadState");
    register_fn("ekNvsT22rsY", "libSceAudioOut", "sceAudioOutOpen", "ps4::runtime::orbis::sceAudioOutOpen");
    register_fn("QOQtbeDqsT4", "libSceAudioOut", "sceAudioOutOutput", "ps4::runtime::orbis::sceAudioOutOutput");
    register_fn("s1--uE9m22M", "libSceAudioOut", "sceAudioOutClose", "ps4::runtime::orbis::sceAudioOutClose");

    // Perfil Orbis (PS4)
    register_fn("xbxNPT6934k", "libSceGnmDriver", "sceGnmSubmitCommandBuffers",
                "ps4::runtime::orbis::sceGnmSubmitCommandBuffers", SdkProfile::OrbisPS4);
    register_fn("bQVd5YzCal0", "libSceGnmDriver", "sceGnmSetPsShader",
                "ps4::runtime::orbis::sceGnmSetPsShader", SdkProfile::OrbisPS4);
    register_fn("KXltnCwEJHQ", "libSceGnmDriver", "sceGnmSetCsShader",
                "ps4::runtime::orbis::sceGnmSetCsShader", SdkProfile::OrbisPS4);
    register_fn("jg33rEKLfVs", "libSceGnmDriver", "sceGnmIsUserPaEnabled",
                "ps4::runtime::orbis::sceGnmIsUserPaEnabled", SdkProfile::OrbisPS4);
    register_fn("xbxNatawohc", "libSceGnmDriver", "sceGnmSubmitAndFlipCommandBuffers",
                "ps4::runtime::orbis::sceGnmSubmitAndFlipCommandBuffers", SdkProfile::OrbisPS4);
    register_fn("yvZ73uQUqrk", "libSceGnmDriver", "sceGnmSubmitDone",
                "ps4::runtime::orbis::sceGnmSubmitDone", SdkProfile::OrbisPS4);
    register_fn("QhnyReteJ1M", "libSceGnmDriver", "sceGnmDrawInitDefaultHardwareState175",
                "ps4::runtime::orbis::sceGnmDrawInitDefaultHardwareState175", SdkProfile::OrbisPS4);

    // Perfil Prospero (PS5)
    register_fn("NH6xARDOVv8", "libkernel", "sceKernelGetOperationMode",
                "ps4::runtime::orbis::sceKernelGetOperationMode", SdkProfile::ProsperoPS5);
    register_fn("agcInit0001", "libSceAgc", "sceAgcInit",
                "ps4::runtime::orbis::sceAgcInit", SdkProfile::ProsperoPS5);
    register_fn("agcSubm0002", "libSceAgcDriver", "sceAgcDriverSubmitCommandBuffers",
                "ps4::runtime::orbis::sceAgcDriverSubmitCommandBuffers", SdkProfile::ProsperoPS5);

    // NIDs reais adicionais (libkernel / libc / libSceLibcInternal — PS4 & PS5)
    register_fn("+BzXYkqYeLE", "libkernel", "scePthreadSetspecific", "ps4::runtime::orbis::orbis_syscall");
    register_fn("eoht7mQOCmo", "libkernel", "scePthreadGetspecific", "ps4::runtime::orbis::orbis_syscall");
    register_fn("bzQExy189ZI", "libc", "_init_env", "ps4::runtime::orbis::libc_init_env");
    register_fn("P330P3dFF68", "libc", "Need_sceLibc", "ps4::runtime::orbis::orbis_syscall");
    register_fn("tsvEmnenz48", "libc", "__cxa_atexit", "ps4::runtime::orbis::libc_cxa_atexit");
    register_fn("8G2LB+A3rzg", "libc", "atexit", "ps4::runtime::orbis::libc_atexit");
    register_fn("uMei1W9uyNo", "libc", "exit", "ps4::runtime::orbis::libc_exit");
    register_fn("sqWytnhYdEg", "libc", "_ZNSt8ios_base4InitC1Ev", "ps4::runtime::orbis::scec_ios_base_init");
    register_fn("-Bl9-SZ2noc", "libc", "_ZNSt6_WinitC1Ev", "ps4::runtime::orbis::scec_ios_base_init");
    register_fn("XKRegsFpEpk", "libc", "catchReturnFromMain", "ps4::runtime::orbis::scec_catch_return_from_main");
    register_fn("DuW5ZqZv-70", "libc", "_ZNKSt9exception6_RaiseEv", "ps4::runtime::orbis::scec_exception_raise");
    register_fn("tyHd3P7oDrU", "libc", "_ZNKSt9exception8_DoraiseEv", "ps4::runtime::orbis::scec_exception_raise");
    register_fn("N2f485TmJms", "libc", "_ZNSt8ios_base7failureD1Ev", "ps4::runtime::orbis::scec_ios_base_failure_destructor");
    register_fn("fjG5plxblj8", "libc", "_ZNSt8ios_base7failureD2Ev", "ps4::runtime::orbis::scec_ios_base_failure_destructor");
    register_fn("oe9tS0VztYk", "libc", "_ZNSt13runtime_errorD2Ev", "ps4::runtime::orbis::scec_ios_base_failure_destructor", SdkProfile::ProsperoPS5);
    register_fn("j4ViWNHEgww", "libc", "strlen", "ps4::runtime::orbis::scec_strlen");
    register_fn("DfivPArhucg", "libc", "memcmp", "ps4::runtime::orbis::scec_memcmp");

    // Exact NID/name matches from zecoxao/sce_symbols aerolib.csv at 6fd62a1.
    // Map only functions backed by implemented local libc/C++ runtime behavior.
    register_fn("tIhsqj0qsFE", "libc", "free", "ps4::runtime::orbis::scec_free");
    register_fn("bZx+FFSlkUM", "libc", "_ZdlPvSt11align_val_t", "ps4::runtime::orbis::scec_free");
    register_fn("zr094EQ39Ww", "libc", "__cxa_pure_virtual", "ps4::runtime::orbis::scec_pure_virtual");
    register_fn("qKQiNX91IGo", "libc", "__cxa_rethrow_primary_exception", "ps4::runtime::orbis::scec_rethrow_primary_exception");
    register_fn("qYhnoevd9bI", "libc", "_ZSt9terminatev", "ps4::runtime::orbis::scec_terminate");
    register_fn("eT2UsmTewbU", "libc", "_ZSt11_Xbad_allocv", "ps4::runtime::orbis::scec_bad_alloc");
    register_fn("tQIo+GIPklo", "libc", "_ZSt14_Xlength_errorPKc", "ps4::runtime::orbis::scec_length_error");
    register_fn("PsrRUg671K0", "libc", "__cxa_increment_exception_refcount", "ps4::runtime::orbis::scec_increment_exception_refcount");
    register_fn("MQFPAqQPt1s", "libc", "__cxa_decrement_exception_refcount", "ps4::runtime::orbis::scec_decrement_exception_refcount");
    register_fn("ozMAr28BwSY", "libc", "_ZSt14_Xout_of_rangePKc", "ps4::runtime::orbis::scec_out_of_range");
    register_fn("zlfEH8FmyUA", "libc", "_Stoul", "ps4::runtime::orbis::scec_stoul");
    register_fn("L1SBTkC+Cvw", "libc", "abort", "ps4::runtime::orbis::scec_abort");
    register_fn("MELi-cKqWq0", "libc", "_ZSt19_Xbad_function_callv", "ps4::runtime::orbis::scec_bad_function_call");
    register_fn("DiGVep5yB5w", "libc", "_ZSt13_Execute_onceRSt9once_flagPFiPvS1_PS1_ES1_", "ps4::runtime::orbis::scec_execute_once");
    register_fn("2vDqwBlpF-o", "libc", "strtod", "ps4::runtime::orbis::scec_strtod");
    register_fn("WkkeywLJcgU", "libc", "wcslen", "ps4::runtime::orbis::scec_wcslen");
    register_fn("pNtJdE3x49E", "libc", "wcscmp", "ps4::runtime::orbis::scec_wcscmp");
    register_fn("-kU6bB4M-+k", "libc", "strspn", "ps4::runtime::orbis::scec_strspn");
    register_fn("oVkZ8W8-Q8A", "libc", "strtok", "ps4::runtime::orbis::scec_strtok");
    register_fn("sUP1hBaouOw", "libc", "_Getpctype", "ps4::runtime::orbis::scec_getpctype");
    register_fn("1uJgoVq3bQU", "libc", "_Getptolower", "ps4::runtime::orbis::scec_getptolower");
    register_fn("rcQCUr0EaRU", "libc", "_Getptoupper", "ps4::runtime::orbis::scec_getptoupper");
    register_fn("gQX+4GDQjpM", "libc", "malloc", "ps4::runtime::orbis::scec_malloc");
    register_fn("Ovb2dSJOAuE", "libc", "strcmp", "ps4::runtime::orbis::scec_strcmp");
    register_fn("aesyjrHVWy4", "libc", "strncmp", "ps4::runtime::orbis::scec_strncmp");
    register_fn("Y7aJ1uydPMo", "libc", "realloc", "ps4::runtime::orbis::scec_realloc");
    register_fn("kiZSXIWd9vg", "libc", "strcpy", "ps4::runtime::orbis::scec_strcpy");
    register_fn("Ls4tzzhimqQ", "libc", "strcat", "ps4::runtime::orbis::scec_strcat");
    register_fn("kHg45qPC6f0", "libc", "strncat", "ps4::runtime::orbis::scec_strncat");
    register_fn("M4YYbSFfJ8g", "libc", "setenv", "ps4::runtime::orbis::scec_setenv");
    register_fn("jMB7EFyu30Y", "libc", "sincos", "ps4::runtime::orbis::scec_sincos");
    register_fn("pztV4AF18iI", "libc", "sincosf", "ps4::runtime::orbis::scec_sincosf");
    register_fn("Q8pvJimUWis", "libc", "__isfinitef", "ps4::runtime::orbis::scec_isfinitef");
    register_fn("802pFCwC9w0", "libc", "__udivti3", "ps4::runtime::orbis::scec_udivti3");
    register_fn("2X5agFjKxMc", "libc", "calloc", "ps4::runtime::orbis::scec_calloc");
    register_fn("YQ0navp+YIc", "libc", "puts", "ps4::runtime::orbis::scec_puts");
    register_fn("Q3VBxCXhUHs", "libc", "memcpy", "ps4::runtime::orbis::scec_memcpy");
    register_fn("8zTFvBIAIN8", "libc", "memset", "ps4::runtime::orbis::scec_memset");
    register_fn("3GPpjQdAMTw", "libc", "__cxa_guard_acquire", "ps4::runtime::orbis::scec_cxa_guard_acquire");
    register_fn("9rAeANT2tyE", "libc", "__cxa_guard_release", "ps4::runtime::orbis::scec_cxa_guard_release");
    // Additional PS4/PS5 NID variants whose implementations already exist in this runtime.
    register_fn("1jfXLRVzisc", "libkernel", "sceKernelUsleep", "ps4::runtime::orbis::sceKernelUsleep");
    register_fn("4J2sUJmuHZQ", "libkernel", "sceKernelGetProcessTime", "ps4::runtime::orbis::sceKernelGetProcessTime");
    register_fn("f7KBOafysXo", "libkernel", "sceKernelGetModuleInfoFromAddr", "ps4::runtime::orbis::sceKernelGetModuleInfoFromAddr");
    register_fn("crb5j7mkk1c", "libkernel", "_is_signal_return", "ps4::runtime::orbis::is_signal_return");
    register_fn("tZY4+SZNFhA", "libkernel", "msync", "ps4::runtime::orbis::msync");
    register_fn("zE-wXIZjLoM", "libkernel", "sceKernelDebugRaiseExceptionOnReleaseMode", "ps4::runtime::orbis::sceKernelDebugRaiseExceptionOnReleaseMode");
    register_fn("OMDRKKAZ8I4", "libkernel", "sceKernelDebugRaiseException", "ps4::runtime::orbis::sceKernelDebugRaiseException");
    register_fn("1G3lF1Gg1k8", "libkernel", "sceKernelOpen", "ps4::runtime::orbis::sceKernelOpen");
    register_fn("UK2Tl2DWUns", "libkernel", "sceKernelClose", "ps4::runtime::orbis::sceKernelClose");
    register_fn("rTXw65xmLIA", "libkernel", "sceKernelAllocateDirectMemory", "ps4::runtime::orbis::sceKernelAllocateDirectMemory");
    register_fn("wzvqT4UqKX8", "libkernel", "sceKernelLoadStartModule", "ps4::runtime::orbis::sceKernelLoadStartModule");
    register_fn("aI+OeCz8xrQ", "libkernel", "scePthreadSelf", "ps4::runtime::orbis::scePthreadSelf");
    register_fn("hv1luiJrqQM", "libScePad", "scePadInit", "ps4::runtime::orbis::scePadInit");
    register_fn("j3YMu1MVNNo", "libSceUserService", "sceUserServiceInitialize", "ps4::runtime::orbis::sceUserServiceInitialize");
    register_fn("CdWp0oHWGr0", "libSceUserService", "sceUserServiceGetInitialUser", "ps4::runtime::orbis::sceUserServiceGetInitialUser");
    register_fn("cmo1RIYva9o", "libkernel", "scePthreadMutexInit", "ps4::runtime::orbis::scePthreadMutexInit");
    register_fn("L-Q3LEjIbgA", "libkernel", "sceKernelMapDirectMemory", "ps4::runtime::orbis::sceKernelMapDirectMemory");
    register_fn("2Of0f+3mhhE", "libkernel", "scePthreadMutexDestroy", "ps4::runtime::orbis::scePthreadMutexDestroy");
    register_fn("9UK1vLZQft4", "libkernel", "scePthreadMutexLock", "ps4::runtime::orbis::scePthreadMutexLock");
    register_fn("tn3VlD0hG60", "libkernel", "scePthreadMutexUnlock", "ps4::runtime::orbis::scePthreadMutexUnlock");
    register_fn("xk0AcarP3V4", "libScePad", "scePadOpen", "ps4::runtime::orbis::scePadOpen");
    register_fn("eV9wAD2riIA", "libkernel", "sceKernelStat", "ps4::runtime::orbis::sceKernelStat");
    register_fn("oib76F-12fk", "libkernel", "sceKernelLseek", "ps4::runtime::orbis::sceKernelLseek");
    register_fn("Cg4srZ6TKbU", "libkernel", "sceKernelRead", "ps4::runtime::orbis::sceKernelRead");
    register_fn("4wSze92BhLI", "libkernel", "sceKernelWrite", "ps4::runtime::orbis::sceKernelWrite");
    register_fn("kBwCPsYX-m4", "libkernel", "sceKernelFstat", "ps4::runtime::orbis::sceKernelFstat");
    register_fn("U46NwOiJpys", "libSceVideoOut", "sceVideoOutSubmitFlip", "ps4::runtime::orbis::sceVideoOutSubmitFlip");
    register_fn("QBi7HCK03hw", "libkernel", "sceKernelClockGettime", "ps4::runtime::orbis::sceKernelClockGettime");
    register_fn("6UgtwV+0zb4", "libkernel", "scePthreadCreate", "ps4::runtime::orbis::scePthreadCreate");
    register_fn("BpFoboUJoZU", "libkernel", "sceKernelCreateEventFlag", "ps4::runtime::orbis::sceKernelCreateEventFlag",
                SdkProfile::OrbisPS4);
    register_fn("IOnSvHzqu6A", "libkernel", "sceKernelSetEventFlag", "ps4::runtime::orbis::sceKernelSetEventFlag",
                SdkProfile::OrbisPS4);
    register_fn("gfP0im5Z3g0", "libc", "ldiv", "ps4::runtime::orbis::scec_ldiv");
    register_fn("onNY9Byn-W8", "libkernel", "scePthreadJoin", "ps4::runtime::orbis::scePthreadJoin");
    register_fn("s1--uE9mBFw", "libSceAudioOut", "sceAudioOutClose", "ps4::runtime::orbis::sceAudioOutClose");
    register_fn("Zxa0VhQVTsk", "libkernel", "sceKernelWaitSema", "ps4::runtime::orbis::sceKernelWaitSema");
    register_fn("188x57JYp0g", "libkernel", "sceKernelCreateSema", "ps4::runtime::orbis::sceKernelCreateSema");
    register_fn("4czppHBiriw", "libkernel", "sceKernelSignalSema", "ps4::runtime::orbis::sceKernelSignalSema");
    register_fn("R1Jvn8bSCW8", "libkernel", "sceKernelDeleteSema", "ps4::runtime::orbis::sceKernelDeleteSema");
    register_fn("D0OdFMjp46I", "libkernel", "sceKernelCreateEqueue", "ps4::runtime::orbis::sceKernelCreateEqueue",
                SdkProfile::OrbisPS4);
    register_fn("QKd0qM58Qes", "libkernel", "sceKernelStopUnloadModule", "ps4::runtime::orbis::sceKernelStopUnloadModule");
    register_fn("Ujf3KzMvRmI", "libc", "memalign", "ps4::runtime::orbis::scec_memalign");
    register_fn("OGybVuPAhAY", "libc", "reallocalign", "ps4::runtime::orbis::scec_reallocalign");
    register_fn("EH-x713A99c", "libc", "atan2f", "ps4::runtime::orbis::scec_atan2f");
    register_fn("HUbZmOnT-Dg", "libc", "atan2", "ps4::runtime::orbis::scec_atan2");
    register_fn("tcVi5SivF7Q", "libc", "sprintf", "ps4::runtime::orbis::scec_sprintf");
    register_fn("eLdDw6l0-bU", "libc", "snprintf", "ps4::runtime::orbis::scec_snprintf");
    register_fn("hcuQgD53UxM", "libc", "printf", "ps4::runtime::orbis::scec_printf");
    register_fn("kALvdgEv5ME", "libc", "_Locksyslock", "ps4::runtime::orbis::scec_locksyslock");
    register_fn("9nf8joUTSaQ", "libc", "_Unlocksyslock", "ps4::runtime::orbis::scec_unlocksyslock");
    register_fn("iPBqs+YUUFw", "libc", "_Atomic_fetch_add_4", "ps4::runtime::orbis::scec_atomic_fetch_add4");
    register_fn("2HnmKiLmV6s", "libc", "_Atomic_fetch_sub_4", "ps4::runtime::orbis::scec_atomic_fetch_sub4");
    register_fn("cjZEuzHkgng", "libc", "_Atomic_load_4", "ps4::runtime::orbis::scec_atomic_load4");
    register_fn("HMRMLOwOFIQ", "libc", "_Atomic_store_4", "ps4::runtime::orbis::scec_atomic_store4");
    register_fn("-EgDt569OVo", "libc", "_Atomic_exchange_4", "ps4::runtime::orbis::scec_atomic_exchange4");
    register_fn("s+LfDF7LKxM", "libc", "_Atomic_compare_exchange_strong_4", "ps4::runtime::orbis::scec_atomic_compare_exchange4");
    register_fn("0AgCOypbQ90", "libc", "_Atomic_compare_exchange_weak_4", "ps4::runtime::orbis::scec_atomic_compare_exchange4");
    register_fn("lku-VgKK0RE", "libc", "__atomic_compare_exchange_4", "ps4::runtime::orbis::scec_atomic_compare_exchange4");
    register_fn("6sJWiWSRuqk", "libc", "strncpy", "ps4::runtime::orbis::scec_strncpy");
    register_fn("5jNubw4vlAA", "libc", "strnlen", "ps4::runtime::orbis::scec_strnlen");
    register_fn("ob5xAW4ln-0", "libc", "strchr", "ps4::runtime::orbis::scec_strchr");
    register_fn("9yDWMxEFdJU", "libc", "strrchr", "ps4::runtime::orbis::scec_strrchr");
    register_fn("8u8lPzUEq+U", "libc", "memchr", "ps4::runtime::orbis::scec_memchr");
    register_fn("viiwFMaNamA", "libc", "strstr", "ps4::runtime::orbis::scec_strstr");
    register_fn("5TjaJwkLWxE", "libc", "bcmp", "ps4::runtime::orbis::scec_bcmp");
    register_fn("mXlxhmLNMPg", "libc", "strtol", "ps4::runtime::orbis::scec_strtol");
    register_fn("5OqszGpy7Mg", "libc", "strtoull", "ps4::runtime::orbis::scec_strtoull");
    register_fn("QW2jL1J5rwY", "libc", "_ZNSt6locale5facet9_RegisterEv",
                "ps4::runtime::orbis::scec_locale_facet_register");
    register_fn("hEQ2Yi4PJXA", "libc", "_ZNSt6locale16_GetgloballocaleEv", "ps4::runtime::orbis::scec_locale_get_global");
    register_fn("1TaQLyPDJEY", "libc", "_ZNSt6locale16_SetgloballocaleEPv", "ps4::runtime::orbis::scec_locale_set_global");
    register_fn("AEJdIVZTEmo", "libc", "qsort", "ps4::runtime::orbis::scec_qsort");
    register_fn("GfxAp9Xyiqs", "libc", "__isnan", "ps4::runtime::orbis::scec_isnan");
    register_fn("lA94ZgT+vMM", "libc", "__isnanf", "ps4::runtime::orbis::scec_isnanf");
    register_fn("V02oFv+-JzA", "libc", "__isinf", "ps4::runtime::orbis::scec_isinf");
    register_fn("rDMyAf1Jhug", "libc", "__isinff", "ps4::runtime::orbis::scec_isinff");
    register_fn("G7yOZJObV+4", "libc", "qsort_s", "ps4::runtime::orbis::scec_qsort_s");
    register_fn("+P6FRGH4LfA", "libc", "memmove", "ps4::runtime::orbis::scec_memmove");
    register_fn("AV6ipCNa4Rw", "libc", "strcasecmp", "ps4::runtime::orbis::scec_strcasecmp");
    register_fn("pXvbDfchu6k", "libc", "strncasecmp", "ps4::runtime::orbis::scec_strncasecmp");
    register_fn("h8GwqPFbu6I", "libc", "memset_s", "ps4::runtime::orbis::scec_memset_s");
    register_fn("MEmOxq+imm4", "libc", "memccpy", "ps4::runtime::orbis::scec_memccpy");
    register_fn("Q2V+iqvjgC0", "libc", "vsnprintf", "ps4::runtime::orbis::scec_vsnprintf");
    register_fn("jbz9I9vkqkk", "libc", "vsprintf", "ps4::runtime::orbis::scec_vsprintf");
    register_fn("g7zzzLDYGw0", "libc", "strdup", "ps4::runtime::orbis::scec_strdup");
    register_fn("xeYO4u7uyJ0", "libc", "fopen", "ps4::runtime::orbis::scec_fopen");
    register_fn("lbB+UlZqVG0", "libc", "fread", "ps4::runtime::orbis::scec_fread");
    register_fn("rQFVBXp-Cxg", "libc", "fseek", "ps4::runtime::orbis::scec_fseek");
    register_fn("Qazy8LmXTvw", "libc", "ftell", "ps4::runtime::orbis::scec_ftell");
    register_fn("uodLYyUip20", "libc", "fclose", "ps4::runtime::orbis::scec_fclose");
    register_fn("MpxhMh8QFro", "libc", "fwrite", "ps4::runtime::orbis::scec_fwrite");
    register_fn("MUjC4lbHrK4", "libc", "fflush", "ps4::runtime::orbis::scec_fflush");
    register_fn("AEuF3F2f8TA", "libc", "fgetc", "ps4::runtime::orbis::scec_fgetc");
    register_fn("aZK8lNei-Qw", "libc", "fputc", "ps4::runtime::orbis::scec_fputc");
    register_fn("pDBDcY6uLSA", "libc", "vfprintf", "ps4::runtime::orbis::scec_vfprintf");
    register_fn("5ZkEP3Rq7As", "libc", "cbrt", "ps4::runtime::orbis::scec_cbrt");
    register_fn("GlelR9EEeck", "libc", "cbrtf", "ps4::runtime::orbis::scec_cbrtf");
    register_fn("0WMHDb5Dt94", "libc", "modf", "ps4::runtime::orbis::scec_modf");
    register_fn("xEszJVGpybs", "libc", "sprintf_s", "ps4::runtime::orbis::scec_sprintf_s");
    register_fn("wLlFkwG9UcQ", "libc", "time", "ps4::runtime::orbis::scec_time");
    register_fn("1mecP7RgI2A", "libc", "gmtime", "ps4::runtime::orbis::scec_gmtime");
    register_fn("Q1BL70XVV0o", "libc", "uncaught_exception", "ps4::runtime::orbis::scec_uncaught_exception");
    register_fn("1Pk0qZQGeWo", "libc", "sscanf", "ps4::runtime::orbis::scec_sscanf");
    register_fn("388LcMWHRCA", "libc", "fabs", "ps4::runtime::orbis::scec_fabs");
    register_fn("fmT2cjPoWBs", "libc", "fabsf", "ps4::runtime::orbis::scec_fabsf");
    register_fn("mpcTgMzhUY8", "libc", "floor", "ps4::runtime::orbis::scec_floor");
    register_fn("mKhVDmYciWA", "libc", "floorf", "ps4::runtime::orbis::scec_floorf");
    register_fn("JBcgYuW8lPU", "libc", "acos", "ps4::runtime::orbis::scec_acos");
    register_fn("QI-x0SL8jhw", "libc", "acosf", "ps4::runtime::orbis::scec_acosf");
    register_fn("7Ly52zaL44Q", "libc", "asin", "ps4::runtime::orbis::scec_asin");
    register_fn("GZWjF-YIFFk", "libc", "asinf", "ps4::runtime::orbis::scec_asinf");
    register_fn("OXmauLdQ8kY", "libc", "atan", "ps4::runtime::orbis::scec_atan");
    register_fn("weDug8QD-lE", "libc", "atanf", "ps4::runtime::orbis::scec_atanf");
    register_fn("2WE3BTYVwKM", "libc", "cos", "ps4::runtime::orbis::scec_cos");
    register_fn("-P6FNMzk2Kc", "libc", "cosf", "ps4::runtime::orbis::scec_cosf");
    register_fn("NVadfnzQhHQ", "libc", "exp", "ps4::runtime::orbis::scec_exp");
    register_fn("8zsu04XNsZ4", "libc", "expf", "ps4::runtime::orbis::scec_expf");
    register_fn("pKwslsMUmSk", "libc", "fmod", "ps4::runtime::orbis::scec_fmod");
    register_fn("88Vv-AzHVj8", "libc", "fmodf", "ps4::runtime::orbis::scec_fmodf");
    register_fn("rtV7-jWC6Yg", "libc", "log", "ps4::runtime::orbis::scec_log");
    register_fn("RQXLbdT2lc4", "libc", "logf", "ps4::runtime::orbis::scec_logf");
    register_fn("9LCjpWyQ5Zc", "libc", "pow", "ps4::runtime::orbis::scec_pow");
    register_fn("1D0H2KNjshE", "libc", "powf", "ps4::runtime::orbis::scec_powf");
    register_fn("H8ya2H00jbI", "libc", "sin", "ps4::runtime::orbis::scec_sin");
    register_fn("Q4rRL34CEeE", "libc", "sinf", "ps4::runtime::orbis::scec_sinf");
    register_fn("T7uyNqP7vQA", "libc", "tan", "ps4::runtime::orbis::scec_tan");
    register_fn("ZE6RNL+eLbk", "libc", "tanf", "ps4::runtime::orbis::scec_tanf");
    register_fn("V23qt24VPVs", "libc", "_ZSt17iostream_categoryv",
                "ps4::runtime::orbis::scec_iostream_category");
    register_fn("dnaeGXbjP6E", "libc", "exp2", "ps4::runtime::orbis::scec_exp2");
    register_fn("wuAQt-j+p4o", "libc", "exp2f", "ps4::runtime::orbis::scec_exp2f");
    register_fn("JrwFIMzKNr0", "libc", "ldexp", "ps4::runtime::orbis::scec_ldexp");
    register_fn("kn0yiYeExgA", "libc", "ldexpf", "ps4::runtime::orbis::scec_ldexpf");
    register_fn("WuMbPBKN1TU", "libc", "log10", "ps4::runtime::orbis::scec_log10");
    register_fn("lhpd6Wk6ccs", "libc", "log10f", "ps4::runtime::orbis::scec_log10f");
    register_fn("Y5DhuDKGlnQ", "libc", "log2", "ps4::runtime::orbis::scec_log2");
    register_fn("hsi9drzHR2k", "libc", "log2f", "ps4::runtime::orbis::scec_log2f");
    register_fn("c+4r-T-tEIc", "libc", "nearbyintf", "ps4::runtime::orbis::scec_nearbyintf");
    // libc POSIX aliases share the Orbis kernel ABI and implementations.
    register_fn("wuCroIGjt2g", "libc", "open", "ps4::runtime::orbis::sceKernelOpen");
    register_fn("AqBioC2vF3I", "libc", "read", "ps4::runtime::orbis::sceKernelRead");
    register_fn("FN4gaPmuFV8", "libc", "write", "ps4::runtime::orbis::sceKernelWrite");
    register_fn("bY-PO6JhzhQ", "libc", "close", "ps4::runtime::orbis::sceKernelClose");
    register_fn("Oy6IpwgtYOk", "libc", "lseek", "ps4::runtime::orbis::sceKernelLseek");
    register_fn("E6ao34wPw+U", "libc", "stat", "ps4::runtime::orbis::sceKernelStat");
    register_fn("n88vx3C5nW8", "libc", "gettimeofday", "ps4::runtime::orbis::sceKernelGettimeofday");
    register_fn("lLMT9vJAck0", "libc", "clock_gettime", "ps4::runtime::orbis::sceKernelClockGettime");
    register_fn("Nlev7Lg8k3A", "libSceNet", "sceNetInit", "ps4::runtime::orbis::sceNetInit", SdkProfile::OrbisPS4);
    register_fn("w3BY+tAEiQY", "libSceVideoOut", "sceVideoOutRegisterBuffers",
                "ps4::runtime::orbis::sceVideoOutRegisterBuffers", SdkProfile::OrbisPS4);
    register_fn("zwY0YV91TTI", "libSceGnmDriver", "sceGnmSubmitCommandBuffers",
                "ps4::runtime::orbis::sceGnmSubmitCommandBuffers", SdkProfile::OrbisPS4);
    register_fn("ttHNfU+qDBU", "libc", "pthread_mutex_init", "ps4::runtime::orbis::scePthreadMutexInit");
    register_fn("ltCfaGr2JGE", "libc", "pthread_mutex_destroy", "ps4::runtime::orbis::scePthreadMutexDestroy");
    register_fn("7H0iTOciTLo", "libc", "pthread_mutex_lock", "ps4::runtime::orbis::scePthreadMutexLock");
    register_fn("2Z+PpY6CaJg", "libc", "pthread_mutex_unlock", "ps4::runtime::orbis::scePthreadMutexUnlock");
    register_fn("K-jXhbt2gn4", "libc", "pthread_mutex_trylock", "ps4::runtime::orbis::scePthreadMutexTrylock", SdkProfile::OrbisPS4);
    register_fn("EotR8a3ASf4", "libc", "pthread_self", "ps4::runtime::orbis::scePthreadSelf");
    register_fn("fgxnMeTNUtY", "libkernel", "sceKernelGetProcessTimeCounter",
                "ps4::runtime::orbis::sceKernelGetProcessTimeCounter", SdkProfile::OrbisPS4);
    register_fn("1j3S3n-tTW4", "libkernel", "sceKernelGetTscFrequency",
                "ps4::runtime::orbis::sceKernelGetProcessTimeCounterFrequency", SdkProfile::OrbisPS4);
    register_fn("BNowx2l588E", "libkernel", "sceKernelGetProcessTimeCounterFrequency",
                "ps4::runtime::orbis::sceKernelGetProcessTimeCounterFrequency", SdkProfile::OrbisPS4);
    register_fn("-2IRUCO--PM", "libkernel", "sceKernelReadTsc",
                "ps4::runtime::orbis::sceKernelReadTsc", SdkProfile::OrbisPS4);
    register_fn("gacfOmO8hNs", "libc", "ceil", "ps4::runtime::orbis::scec_ceil");
    register_fn("GAUuLKGhsCw", "libc", "ceilf", "ps4::runtime::orbis::scec_ceilf");
    register_fn("3+UPM-9E6xY", "libc", "modff", "ps4::runtime::orbis::scec_modff");

    // libc
    register_fn("libc_puts",    "libc", "puts",    "ps4::runtime::orbis::scec_puts");
    register_fn("libc_strlen",  "libc", "strlen",  "ps4::runtime::orbis::scec_strlen");
    register_fn("YaHc3GS7y7g", "libc", "_Mtx_init", "ps4::runtime::orbis::libc_mtx_init");
    register_fn("iS4aWbUonl0", "libc", "_Mtx_lock", "ps4::runtime::orbis::libc_mtx_lock");
    register_fn("gTuXQwP9rrs", "libc", "_Mtx_unlock", "ps4::runtime::orbis::libc_mtx_unlock");
    register_fn("5Lf51jvohTQ", "libc", "_Mtx_destroy", "ps4::runtime::orbis::libc_mtx_destroy");
    register_fn("k6pGNMwJB08", "libc", "_Mtx_trylock", "ps4::runtime::orbis::libc_mtx_trylock");
    register_fn("SreZybSRWpU", "libc", "_Cnd_init", "ps4::runtime::orbis::libc_cnd_init");
    register_fn("7yMFgcS8EPA", "libc", "_Cnd_destroy", "ps4::runtime::orbis::libc_cnd_destroy");
    register_fn("VsP3daJgmVA", "libc", "_Cnd_broadcast", "ps4::runtime::orbis::libc_cnd_broadcast");
    register_fn("0uuqgRz9qfo", "libc", "_Cnd_signal", "ps4::runtime::orbis::libc_cnd_signal");
    register_fn("vEaqE-7IZYc", "libc", "_Cnd_wait", "ps4::runtime::orbis::libc_cnd_wait");
    register_fn("McaImWKXong", "libc", "_Cnd_timedwait", "ps4::runtime::orbis::libc_cnd_timedwait");
    register_fn("Ou3iL1abvng", "libkernel", "__stack_chk_fail", "ps4::runtime::orbis::scec_stack_chk_fail");
    register_fn("VkTAsrZDcJ0", "libkernel", "sigfillset", "ps4::runtime::orbis::sigfillset");
    register_fn("aPcyptbOiZs", "libkernel", "sigprocmask", "ps4::runtime::orbis::sigprocmask");
    register_fn("k+AXqu2-eBc", "libkernel", "getpagesize", "ps4::runtime::orbis::getpagesize");
    register_fn("BPE9s9vQQXo", "libkernel", "mmap", "ps4::runtime::orbis::mmap");
    register_fn("mqULNdimTn0", "libc", "pthread_key_create", "ps4::runtime::orbis::pthread_key_create");
    register_fn("6BpEZuDT7YI", "libc", "pthread_key_delete", "ps4::runtime::orbis::pthread_key_delete");
    register_fn("0-KXaS70xy4", "libc", "pthread_getspecific", "ps4::runtime::orbis::pthread_getspecific");
    register_fn("WrOLvHU0yQM", "libc", "pthread_setspecific", "ps4::runtime::orbis::pthread_setspecific");
    register_fn("0TyVk4MSLt0", "libc", "pthread_cond_init", "ps4::runtime::orbis::pthread_cond_init");
    register_fn("RXXqi4CtF8w", "libc", "pthread_cond_destroy", "ps4::runtime::orbis::pthread_cond_destroy");
    register_fn("2MOy+rUfuhQ", "libc", "pthread_cond_signal", "ps4::runtime::orbis::pthread_cond_signal");
    register_fn("mkx2fVhNMsg", "libc", "pthread_cond_broadcast", "ps4::runtime::orbis::pthread_cond_broadcast");
    register_fn("Op8TBGY5KHg", "libc", "pthread_cond_wait", "ps4::runtime::orbis::pthread_cond_wait");
    register_fn("27bAgiJmOh0", "libc", "pthread_cond_timedwait", "ps4::runtime::orbis::pthread_cond_timedwait");
    register_fn("rcrVFJsQWRY", "libkernel", "scePthreadGetaffinity", "ps4::runtime::orbis::scePthreadGetaffinity");
    register_fn("bt3CTBKmGyI", "libkernel", "scePthreadSetaffinity", "ps4::runtime::orbis::scePthreadSetaffinity");
    register_fn("KuOuD58hqn4", "libc", "malloc_stats_fast", "ps4::runtime::orbis::scec_malloc_stats_fast");
    register_fn("W0Hpm2X0uPE", "libkernel", "scePthreadSetprio", "ps4::runtime::orbis::scePthreadSetprio");
    register_fn("1tKyG7RlMJo", "libkernel", "scePthreadGetprio", "ps4::runtime::orbis::scePthreadGetprio");
    register_fn("rVjRvHJ0X6c", "libkernel", "sceKernelVirtualQuery", "ps4::runtime::orbis::sceKernelVirtualQuery");
    register_fn("35NoyMOtYpE", "Il2CppUserAssemblies", "SetDataFolder", "ps4::runtime::orbis::set_data_folder");
    register_fn("pO96TwzOm5E", "libkernel", "sceKernelGetDirectMemorySize", "ps4::runtime::orbis::sceKernelGetDirectMemorySize");
    register_fn("BHouLQzh0X0", "libkernel", "sceKernelDirectMemoryQuery", "ps4::runtime::orbis::sceKernelDirectMemoryQuery");
    register_fn("libc_malloc",  "libc", "malloc",  "ps4::runtime::orbis::scec_malloc");
    register_fn("libc_free",    "libc", "free",    "ps4::runtime::orbis::scec_free");
    register_fn("libc_calloc",  "libc", "calloc",  "ps4::runtime::orbis::scec_calloc");
    register_fn("libc_realloc", "libc", "realloc", "ps4::runtime::orbis::scec_realloc");
    register_fn("libc_memcpy",  "libc", "memcpy",  "ps4::runtime::orbis::scec_memcpy");
    register_fn("libc_memset",  "libc", "memset",  "ps4::runtime::orbis::scec_memset");
    register_fn("libc_memcmp",  "libc", "memcmp",  "ps4::runtime::orbis::scec_memcmp");
    register_fn("libc_strcmp",  "libc", "strcmp",  "ps4::runtime::orbis::scec_strcmp");
}

void NidResolver::register_fn(const std::string& nid,
                              const std::string& module_name,
                              const std::string& symbol_name,
                              const std::string& hle_stub_name,
                              SdkProfile profile) {
    OrbisFunctionInfo info{nid, module_name, symbol_name, hle_stub_name};
    if (profile == SdkProfile::OrbisPS4) {
        orbis_by_nid_[nid] = info;
        orbis_by_symbol_[symbol_name] = info;
    } else if (profile == SdkProfile::ProsperoPS5) {
        prospero_by_nid_[nid] = info;
        prospero_by_symbol_[symbol_name] = info;
    } else {
        common_by_nid_[nid] = info;
        common_by_symbol_[symbol_name] = info;
    }
}

size_t NidResolver::count_for_profile(SdkProfile profile) const {
    if (profile == SdkProfile::OrbisPS4)    return orbis_by_nid_.size();
    if (profile == SdkProfile::ProsperoPS5) return prospero_by_nid_.size();
    return common_by_nid_.size();
}

std::optional<OrbisFunctionInfo> NidResolver::resolve_nid(const std::string& nid) const {
    if (auto it = common_by_nid_.find(nid); it != common_by_nid_.end())     return it->second;
    if (auto it = orbis_by_nid_.find(nid); it != orbis_by_nid_.end())       return it->second;
    if (auto it = prospero_by_nid_.find(nid); it != prospero_by_nid_.end()) return it->second;
    return std::nullopt;
}

std::optional<OrbisFunctionInfo> NidResolver::resolve_nid(const std::string& nid, SdkProfile profile) const {
    if (profile == SdkProfile::OrbisPS4) {
        if (auto it = orbis_by_nid_.find(nid); it != orbis_by_nid_.end()) return it->second;
    } else if (profile == SdkProfile::ProsperoPS5) {
        if (auto it = prospero_by_nid_.find(nid); it != prospero_by_nid_.end()) return it->second;
    }
    if (auto it = common_by_nid_.find(nid); it != common_by_nid_.end()) return it->second;
    return std::nullopt;
}

std::optional<OrbisFunctionInfo> NidResolver::resolve_symbol(const std::string& symbol_name) const {
    const auto hash_pos = symbol_name.find('#');
    if (hash_pos != std::string::npos) {
        const std::string nid = symbol_name.substr(0, hash_pos);
        if (auto found = resolve_nid(nid)) {
            return found;
        }
    }
    if (auto it = common_by_symbol_.find(symbol_name); it != common_by_symbol_.end())     return it->second;
    if (auto it = orbis_by_symbol_.find(symbol_name); it != orbis_by_symbol_.end())       return it->second;
    if (auto it = prospero_by_symbol_.find(symbol_name); it != prospero_by_symbol_.end()) return it->second;
    return std::nullopt;
}

std::optional<OrbisFunctionInfo> NidResolver::resolve_symbol(const std::string& symbol_name, SdkProfile profile) const {
    const auto hash_pos = symbol_name.find('#');
    if (hash_pos != std::string::npos) {
        const std::string nid = symbol_name.substr(0, hash_pos);
        if (auto found = resolve_nid(nid, profile)) {
            return found;
        }
    }
    if (profile == SdkProfile::OrbisPS4) {
        if (auto it = orbis_by_symbol_.find(symbol_name); it != orbis_by_symbol_.end()) return it->second;
    } else if (profile == SdkProfile::ProsperoPS5) {
        if (auto it = prospero_by_symbol_.find(symbol_name); it != prospero_by_symbol_.end()) return it->second;
    }
    if (auto it = common_by_symbol_.find(symbol_name); it != common_by_symbol_.end()) return it->second;
    return std::nullopt;
}

} // namespace ps4::loader
