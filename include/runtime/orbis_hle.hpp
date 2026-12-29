#pragma once

#include "runtime/cpu_context.hpp"

namespace ps4::runtime::orbis {

// libSceFios2
void sceFiosInitialize(CpuContext& ctx, MemorySpace& mem);
void sceFiosIsInitialized(CpuContext& ctx, MemorySpace& mem);
void sceFiosTerminate(CpuContext& ctx, MemorySpace& mem);

// libkernel
void sceKernelGetOperationMode(CpuContext& ctx, MemorySpace& mem);
void sceKernelIsNeoMode(CpuContext& ctx, MemorySpace& mem);
void sceKernelUsleep(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetProcessTime(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetProcessTimeCounter(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetProcessTimeCounterFrequency(CpuContext& ctx, MemorySpace& mem);
void sceKernelReadTsc(CpuContext& ctx, MemorySpace& mem);
void sceKernelClockGettime(CpuContext& ctx, MemorySpace& mem);
void sceKernelGettimeofday(CpuContext& ctx, MemorySpace& mem);
void sceKernelOpen(CpuContext& ctx, MemorySpace& mem);
void sceKernelRead(CpuContext& ctx, MemorySpace& mem);
void sceKernelPread(CpuContext& ctx, MemorySpace& mem);
void sceKernelWrite(CpuContext& ctx, MemorySpace& mem);
void sceKernelLseek(CpuContext& ctx, MemorySpace& mem);
void sceKernelClose(CpuContext& ctx, MemorySpace& mem);
void sceKernelStat(CpuContext& ctx, MemorySpace& mem);
void sceKernelFstat(CpuContext& ctx, MemorySpace& mem);
void sceKernelLoadStartModule(CpuContext& ctx, MemorySpace& mem);
void sceKernelStopUnloadModule(CpuContext& ctx, MemorySpace& mem);
void sceKernelDlsym(CpuContext& ctx, MemorySpace& mem);
void set_data_folder(CpuContext& ctx, MemorySpace& mem);
void sceKernelDirectMemoryQuery(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetDirectMemorySize(CpuContext& ctx, MemorySpace& mem);
void sceKernelAllocateDirectMemory(CpuContext& ctx, MemorySpace& mem);
void sceKernelMapDirectMemory(CpuContext& ctx, MemorySpace& mem);
void scePthreadSemInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadSemDestroy(CpuContext& ctx, MemorySpace& mem);
void scePthreadSemWait(CpuContext& ctx, MemorySpace& mem);
void scePthreadSemTrywait(CpuContext& ctx, MemorySpace& mem);
void scePthreadSemPost(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadCondattrInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadCondattrDestroy(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrSetstacksize(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrSetdetachstate(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrSetinheritsched(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrSetaffinity(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrSetschedparam(CpuContext& ctx, MemorySpace& mem);
void scePthreadAttrDestroy(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrDestroy(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrSettype(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrGettype(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrSetprotocol(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexattrGetprotocol(CpuContext& ctx, MemorySpace& mem);
void libc_mtx_init(CpuContext& ctx, MemorySpace& mem);
void libc_mtx_lock(CpuContext& ctx, MemorySpace& mem);
void libc_mtx_unlock(CpuContext& ctx, MemorySpace& mem);
void libc_mtx_destroy(CpuContext& ctx, MemorySpace& mem);
void libc_mtx_trylock(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_init(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_destroy(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_signal(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_broadcast(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_wait(CpuContext& ctx, MemorySpace& mem);
void libc_cnd_timedwait(CpuContext& ctx, MemorySpace& mem);
void pthread_key_create(CpuContext& ctx, MemorySpace& mem);
void pthread_key_delete(CpuContext& ctx, MemorySpace& mem);
void pthread_getspecific(CpuContext& ctx, MemorySpace& mem);
void pthread_setspecific(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_init(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_destroy(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_signal(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_broadcast(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_wait(CpuContext& ctx, MemorySpace& mem);
void pthread_cond_timedwait(CpuContext& ctx, MemorySpace& mem);
void tls_get_addr(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetModuleInfoFromAddr(CpuContext& ctx, MemorySpace& mem);
void is_signal_return(CpuContext& ctx, MemorySpace& mem);
void msync(CpuContext& ctx, MemorySpace& mem);
void sceKernelDebugRaiseExceptionOnReleaseMode(CpuContext& ctx, MemorySpace& mem);
void sceKernelDebugRaiseException(CpuContext& ctx, MemorySpace& mem);
void sigfillset(CpuContext& ctx, MemorySpace& mem);
void sigprocmask(CpuContext& ctx, MemorySpace& mem);
void getpagesize(CpuContext& ctx, MemorySpace& mem);
void mmap(CpuContext& ctx, MemorySpace& mem);
void scec_stack_chk_fail(CpuContext& ctx, MemorySpace& mem);
void scePthreadCondInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexInit(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexLock(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexTrylock(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexUnlock(CpuContext& ctx, MemorySpace& mem);
void scePthreadMutexDestroy(CpuContext& ctx, MemorySpace& mem);
void sceKernelCreateSema(CpuContext& ctx, MemorySpace& mem);
void sceKernelWaitSema(CpuContext& ctx, MemorySpace& mem);
void sceKernelSignalSema(CpuContext& ctx, MemorySpace& mem);
void sceKernelDeleteSema(CpuContext& ctx, MemorySpace& mem);
void sceKernelCreateEventFlag(CpuContext& ctx, MemorySpace& mem);
void sceKernelSetEventFlag(CpuContext& ctx, MemorySpace& mem);
void scec_ldiv(CpuContext& ctx, MemorySpace& mem);
void sceKernelCreateEqueue(CpuContext& ctx, MemorySpace& mem);
void scePthreadCreate(CpuContext& ctx, MemorySpace& mem);
void scePthreadJoin(CpuContext& ctx, MemorySpace& mem);
void scePthreadGetprio(CpuContext& ctx, MemorySpace& mem);
void scePthreadSetprio(CpuContext& ctx, MemorySpace& mem);
void sceKernelVirtualQuery(CpuContext& ctx, MemorySpace& mem);
void scePthreadGetaffinity(CpuContext& ctx, MemorySpace& mem);
void scePthreadSetaffinity(CpuContext& ctx, MemorySpace& mem);
void scec_malloc_stats_fast(CpuContext& ctx, MemorySpace& mem);
void scePthreadSelf(CpuContext& ctx, MemorySpace& mem);
void orbis_syscall(CpuContext& ctx, MemorySpace& mem);

// libSceSysmodule
void sceSysmoduleLoadModule(CpuContext& ctx, MemorySpace& mem);

// libSceSystemService
void sceSystemServiceParamGetInt(CpuContext& ctx, MemorySpace& mem);

// libSceErrorDialog / libSceNpCommerce
void sceErrorDialogInitialize(CpuContext& ctx, MemorySpace& mem);
void sceNpCommerceDialogInitialize(CpuContext& ctx, MemorySpace& mem);
void sceCommonDialogInitialize(CpuContext& ctx, MemorySpace& mem);

// libSceUserService
void sceUserServiceInitialize(CpuContext& ctx, MemorySpace& mem);
void sceUserServiceGetInitialUser(CpuContext& ctx, MemorySpace& mem);

// libSceSaveData
void sceSaveDataInitialize(CpuContext& ctx, MemorySpace& mem);
void sceSaveDataMount(CpuContext& ctx, MemorySpace& mem);
void sceSaveDataUmount(CpuContext& ctx, MemorySpace& mem);
void sceSaveDataDelete(CpuContext& ctx, MemorySpace& mem);

// libSceNet
void sceNetInit(CpuContext& ctx, MemorySpace& mem);

// libSceVideoOut & libSceGnmDriver
void sceVideoOutOpen(CpuContext& ctx, MemorySpace& mem);
void sceVideoOutAddFlipEvent(CpuContext& ctx, MemorySpace& mem);
void sceVideoOutSetBufferAttribute(CpuContext& ctx, MemorySpace& mem);
void sceVideoOutRegisterBuffers(CpuContext& ctx, MemorySpace& mem);
void sceVideoOutSubmitFlip(CpuContext& ctx, MemorySpace& mem);
void sceGnmSetCsShader(CpuContext& ctx, MemorySpace& mem);
void sceGnmIsUserPaEnabled(CpuContext& ctx, MemorySpace& mem);
void sceGnmSetPsShader(CpuContext& ctx, MemorySpace& mem);
void sceGnmDrawInitDefaultHardwareState175(CpuContext& ctx, MemorySpace& mem);
void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem);
void sceGnmSubmitAndFlipCommandBuffers(CpuContext& ctx, MemorySpace& mem);
void sceGnmSubmitDone(CpuContext& ctx, MemorySpace& mem);
void sceAgcInit(CpuContext& ctx, MemorySpace& mem);
void sceAgcDriverSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem);

// libScePad
void scePadInit(CpuContext& ctx, MemorySpace& mem);
void scePadOpen(CpuContext& ctx, MemorySpace& mem);
void scePadReadState(CpuContext& ctx, MemorySpace& mem);

// libSceAudioOut
void sceAudioOutOpen(CpuContext& ctx, MemorySpace& mem);
void sceAudioOutOutput(CpuContext& ctx, MemorySpace& mem);
void sceAudioOutClose(CpuContext& ctx, MemorySpace& mem);

// libc
void scec_puts(CpuContext& ctx, MemorySpace& mem);
void scec_strlen(CpuContext& ctx, MemorySpace& mem);
void scec_operator_new(CpuContext& ctx, MemorySpace& mem);
void scec_malloc(CpuContext& ctx, MemorySpace& mem);
void scec_free(CpuContext& ctx, MemorySpace& mem);
void scec_calloc(CpuContext& ctx, MemorySpace& mem);
void scec_realloc(CpuContext& ctx, MemorySpace& mem);
void scec_memcpy(CpuContext& ctx, MemorySpace& mem);
void scec_memmove(CpuContext& ctx, MemorySpace& mem);
void scec_strcasecmp(CpuContext& ctx, MemorySpace& mem);
void scec_strncasecmp(CpuContext& ctx, MemorySpace& mem);
void scec_memset_s(CpuContext& ctx, MemorySpace& mem);
void scec_memccpy(CpuContext& ctx, MemorySpace& mem);
void scec_strdup(CpuContext& ctx, MemorySpace& mem);
void scec_fopen(CpuContext& ctx, MemorySpace& mem);
void scec_fread(CpuContext& ctx, MemorySpace& mem);
void scec_fseek(CpuContext& ctx, MemorySpace& mem);
void scec_ftell(CpuContext& ctx, MemorySpace& mem);
void scec_fclose(CpuContext& ctx, MemorySpace& mem);
void scec_fwrite(CpuContext& ctx, MemorySpace& mem);
void scec_fflush(CpuContext& ctx, MemorySpace& mem);
void scec_fgetc(CpuContext& ctx, MemorySpace& mem);
void scec_fputc(CpuContext& ctx, MemorySpace& mem);
void scec_vfprintf(CpuContext& ctx, MemorySpace& mem);
void scec_cbrt(CpuContext& ctx, MemorySpace& mem);
void scec_cbrtf(CpuContext& ctx, MemorySpace& mem);
void scec_modf(CpuContext& ctx, MemorySpace& mem);
void scec_sprintf_s(CpuContext& ctx, MemorySpace& mem);
void scec_time(CpuContext& ctx, MemorySpace& mem);
void scec_gmtime(CpuContext& ctx, MemorySpace& mem);
void scec_pure_virtual(CpuContext& ctx, MemorySpace& mem);
void scec_rethrow_primary_exception(CpuContext& ctx, MemorySpace& mem);
void scec_terminate(CpuContext& ctx, MemorySpace& mem);
void scec_bad_alloc(CpuContext& ctx, MemorySpace& mem);
void scec_length_error(CpuContext& ctx, MemorySpace& mem);
void scec_increment_exception_refcount(CpuContext& ctx, MemorySpace& mem);
void scec_decrement_exception_refcount(CpuContext& ctx, MemorySpace& mem);
void scec_out_of_range(CpuContext& ctx, MemorySpace& mem);
void scec_stoul(CpuContext& ctx, MemorySpace& mem);
void scec_abort(CpuContext& ctx, MemorySpace& mem);
void scec_bad_function_call(CpuContext& ctx, MemorySpace& mem);
void scec_execute_once(CpuContext& ctx, MemorySpace& mem);
void scec_strtod(CpuContext& ctx, MemorySpace& mem);
void scec_wcslen(CpuContext& ctx, MemorySpace& mem);
void scec_wcscmp(CpuContext& ctx, MemorySpace& mem);
void scec_strspn(CpuContext& ctx, MemorySpace& mem);
void scec_strtok(CpuContext& ctx, MemorySpace& mem);
void scec_getpctype(CpuContext& ctx, MemorySpace& mem);
void scec_getptolower(CpuContext& ctx, MemorySpace& mem);
void scec_getptoupper(CpuContext& ctx, MemorySpace& mem);
struct GuestProcessExit { int code; };
void libc_exit(CpuContext& ctx, MemorySpace& mem);
void libc_init_env(CpuContext& ctx, MemorySpace& mem);
void libc_atexit(CpuContext& ctx, MemorySpace& mem);
void libc_cxa_atexit(CpuContext& ctx, MemorySpace& mem);
void scec_ios_base_init(CpuContext& ctx, MemorySpace& mem);
void scec_catch_return_from_main(CpuContext& ctx, MemorySpace& mem);
void scec_exception_raise(CpuContext& ctx, MemorySpace& mem);
void scec_ios_base_failure_destructor(CpuContext& ctx, MemorySpace& mem);
void scec_uncaught_exception(CpuContext& ctx, MemorySpace& mem);
void scec_sscanf(CpuContext& ctx, MemorySpace& mem);
void scec_fabs(CpuContext& ctx, MemorySpace& mem);
void scec_fabsf(CpuContext& ctx, MemorySpace& mem);
void scec_floor(CpuContext& ctx, MemorySpace& mem);
void scec_floorf(CpuContext& ctx, MemorySpace& mem);
void scec_ceil(CpuContext& ctx, MemorySpace& mem);
void scec_ceilf(CpuContext& ctx, MemorySpace& mem);
void scec_modff(CpuContext& ctx, MemorySpace& mem);
void scec_vsnprintf(CpuContext& ctx, MemorySpace& mem);
void scec_vsprintf(CpuContext& ctx, MemorySpace& mem);
void scec_memset(CpuContext& ctx, MemorySpace& mem);
void scec_memcmp(CpuContext& ctx, MemorySpace& mem);
void scec_strcmp(CpuContext& ctx, MemorySpace& mem);
void scec_strncmp(CpuContext& ctx, MemorySpace& mem);
void scec_strcpy(CpuContext& ctx, MemorySpace& mem);
void scec_strcat(CpuContext& ctx, MemorySpace& mem);
void scec_strncat(CpuContext& ctx, MemorySpace& mem);
void scec_setenv(CpuContext& ctx, MemorySpace& mem);
void scec_sincos(CpuContext& ctx, MemorySpace& mem);
void scec_sincosf(CpuContext& ctx, MemorySpace& mem);
void scec_isfinitef(CpuContext& ctx, MemorySpace& mem);
void scec_udivti3(CpuContext& ctx, MemorySpace& mem);
void scec_cxa_guard_acquire(CpuContext& ctx, MemorySpace& mem);
void scec_cxa_guard_release(CpuContext& ctx, MemorySpace& mem);
void scec_memalign(CpuContext& ctx, MemorySpace& mem);
void scec_reallocalign(CpuContext& ctx, MemorySpace& mem);
void scec_atan2f(CpuContext& ctx, MemorySpace& mem);
void scec_atan2(CpuContext& ctx, MemorySpace& mem);
void scec_sprintf(CpuContext& ctx, MemorySpace& mem);
void scec_snprintf(CpuContext& ctx, MemorySpace& mem);
void scec_printf(CpuContext& ctx, MemorySpace& mem);
void scec_locksyslock(CpuContext& ctx, MemorySpace& mem);
void scec_unlocksyslock(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_fetch_add4(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_fetch_sub4(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_load4(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_store4(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_exchange4(CpuContext& ctx, MemorySpace& mem);
void scec_atomic_compare_exchange4(CpuContext& ctx, MemorySpace& mem);
void scec_strncpy(CpuContext& ctx, MemorySpace& mem);
void scec_strnlen(CpuContext& ctx, MemorySpace& mem);
void scec_strchr(CpuContext& ctx, MemorySpace& mem);
void scec_strrchr(CpuContext& ctx, MemorySpace& mem);
void scec_memchr(CpuContext& ctx, MemorySpace& mem);
void scec_strstr(CpuContext& ctx, MemorySpace& mem);
void scec_bcmp(CpuContext& ctx, MemorySpace& mem);
void scec_strtol(CpuContext& ctx, MemorySpace& mem);
void scec_strtoull(CpuContext& ctx, MemorySpace& mem);
void scec_locale_facet_register(CpuContext& ctx, MemorySpace& mem);
void scec_locale_get_global(CpuContext& ctx, MemorySpace& mem);
void scec_locale_set_global(CpuContext& ctx, MemorySpace& mem);
void scec_qsort(CpuContext& ctx, MemorySpace& mem);
void scec_isnan(CpuContext& ctx, MemorySpace& mem);
void scec_isnanf(CpuContext& ctx, MemorySpace& mem);
void scec_isinf(CpuContext& ctx, MemorySpace& mem);
void scec_isinff(CpuContext& ctx, MemorySpace& mem);
void scec_acos(CpuContext& ctx, MemorySpace& mem);
void scec_acosf(CpuContext& ctx, MemorySpace& mem);
void scec_asin(CpuContext& ctx, MemorySpace& mem);
void scec_asinf(CpuContext& ctx, MemorySpace& mem);
void scec_atan(CpuContext& ctx, MemorySpace& mem);
void scec_atanf(CpuContext& ctx, MemorySpace& mem);
void scec_cos(CpuContext& ctx, MemorySpace& mem);
void scec_cosf(CpuContext& ctx, MemorySpace& mem);
void scec_exp(CpuContext& ctx, MemorySpace& mem);
void scec_expf(CpuContext& ctx, MemorySpace& mem);
void scec_fmod(CpuContext& ctx, MemorySpace& mem);
void scec_fmodf(CpuContext& ctx, MemorySpace& mem);
void scec_log(CpuContext& ctx, MemorySpace& mem);
void scec_logf(CpuContext& ctx, MemorySpace& mem);
void scec_pow(CpuContext& ctx, MemorySpace& mem);
void scec_powf(CpuContext& ctx, MemorySpace& mem);
void scec_sin(CpuContext& ctx, MemorySpace& mem);
void scec_sinf(CpuContext& ctx, MemorySpace& mem);
void scec_tan(CpuContext& ctx, MemorySpace& mem);
void scec_tanf(CpuContext& ctx, MemorySpace& mem);
void scec_exp2(CpuContext& ctx, MemorySpace& mem);
void scec_exp2f(CpuContext& ctx, MemorySpace& mem);
void scec_ldexp(CpuContext& ctx, MemorySpace& mem);
void scec_ldexpf(CpuContext& ctx, MemorySpace& mem);
void scec_log10(CpuContext& ctx, MemorySpace& mem);
void scec_log10f(CpuContext& ctx, MemorySpace& mem);
void scec_log2(CpuContext& ctx, MemorySpace& mem);
void scec_log2f(CpuContext& ctx, MemorySpace& mem);
void scec_nearbyintf(CpuContext& ctx, MemorySpace& mem);
void scec_iostream_category(CpuContext& ctx, MemorySpace& mem);
void scec_qsort_s(CpuContext& ctx, MemorySpace& mem);

} // namespace ps4::runtime::orbis
