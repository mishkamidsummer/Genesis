/* Independent native cheek/cheekbone selection for two-parent Sim faces.
 * No Genesis dependency, UI, CAS exclusion, custom PRNG or persistent DNA.
 * Native names/addresses are inferred from the supplied executable/capture.
 */
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include "MinHook.h"
#include "notices.h"
#include "face_bridge_api.h"
static HINSTANCE g_instance;
#include "genesis_settings.h"

#define VERSION "0.2.1"
#define HOOK_COUNT 4u
#define THREAD_COUNT 64u
#define EVENT_DRAW 0u
#define EVENT_CHEEK 1u
#define EVENT_CHEEKBONES 2u
#define EVENT_BEGIN 3u

typedef struct CpuContext {
    uint32_t edi, esi, ebp, saved_esp, ebx, edx, ecx, eax;
} CpuContext;
typedef struct Signature {
    uint32_t rva, size, reloc;
    BYTE bytes[32];
} Signature;
typedef struct Profile {
    const char *name;
    uint32_t timestamp, image_size, rng_rva, region_table_rva;
    unsigned legacy;
    Signature probes[HOOK_COUNT];
    const Signature *guards;
    unsigned guard_count;
} Profile;
typedef struct ParentFrame {
    uintptr_t geometry[2], dna[2];
} ParentFrame;
typedef struct Pending {
    uintptr_t frame, rng;
    ParentFrame parents;
    unsigned kind, special, ready;
} Pending;
typedef struct ThreadSlot {
    DWORD thread;
    uintptr_t frame;
    ParentFrame parents;
    unsigned eligible;
    Pending pending;
} ThreadSlot;
typedef uint32_t (__attribute__((thiscall)) *NativeRandom)(void *self, unsigned limit);

static uintptr_t g_image;
static const Profile *g_profile;
static HANDLE g_log = INVALID_HANDLE_VALUE;
static HANDLE g_coordinator;
static CRITICAL_SECTION g_lock;
static ThreadSlot g_threads[THREAD_COUNT];
volatile LONG g_enabled;
static volatile LONG g_write_failures;
enum { MODE_STARTING, MODE_WAITING, MODE_RESERVED, MODE_DELEGATED,
       MODE_INSTALLING, MODE_STANDALONE, MODE_FAILED };
static volatile LONG g_mode;
void *g_trampolines[HOOK_COUNT];

#define STR_I(x) #x
#define STR(x) STR_I(x)
#define OBSERVER(name,id) \
void __attribute__((naked,noinline,used)) hook_##name(void) { \
    __asm__("pushfd\n" \
            "cmp DWORD PTR [_g_enabled], 0\n" \
            "je 1f\n" \
            "pushad\n" \
            "cld\n" \
            "mov ebp, esp\n" \
            "sub esp, 528\n" \
            "and esp, -16\n" \
            "fxsave [esp]\n" \
            "fninit\n" \
            "sub esp, 8\n" \
            "mov DWORD PTR [esp], 0x1f80\n" \
            "ldmxcsr [esp]\n" \
            "push " STR(id) "\n" \
            "push ebp\n" \
            "call _trace_event\n" \
            "add esp, 16\n" \
            "fxrstor [esp]\n" \
            "mov esp, ebp\n" \
            "popad\n" \
            "1: popfd\n" \
            "jmp DWORD PTR [_g_trampolines + " STR(id) " * 4]\n"); \
}
OBSERVER(draw,0)
OBSERVER(cheek,1)
OBSERVER(cheekbones,2)
OBSERVER(begin,3)
#include "profiles.h"

static BOOL peek(uintptr_t address, void *out, SIZE_T size) {
    SIZE_T copied = 0;
    return address && ReadProcessMemory(GetCurrentProcess(), (void *)address,
        out, size, &copied) && copied == size;
}
static BOOL word(uintptr_t address, uint32_t *value) {
    uint32_t local;
    if (!peek(address, &local, sizeof(local))) return FALSE;
    *value = local;
    return TRUE;
}
static void line(const char *format, ...) {
    char text[512];
    va_list ap;
    int length;
    DWORD written;
    if (g_log == INVALID_HANDLE_VALUE) return;
    va_start(ap, format); length = vsnprintf(text, sizeof(text)-3, format, ap); va_end(ap);
    if (length < 0) return;
    if (length > (int)sizeof(text)-3) length = (int)sizeof(text)-3;
    text[length++] = '\r'; text[length++] = '\n';
    WriteFile(g_log, text, (DWORD)length, &written, NULL);
    FlushFileBuffers(g_log);
}
static ThreadSlot *thread_slot(DWORD thread, BOOL create) {
    ThreadSlot *free_slot = NULL;
    for (unsigned i=0; i<THREAD_COUNT; ++i) {
        if (g_threads[i].thread == thread) return &g_threads[i];
        if (!g_threads[i].thread && !free_slot) free_slot = &g_threads[i];
    }
    if (create && free_slot && thread) {
        free_slot->thread = thread;
        return free_slot;
    }
    return NULL;
}
static BOOL parents_at(uintptr_t frame, ParentFrame *parents) {
    return frame <= UINTPTR_MAX-20u && peek(frame+4u, parents, sizeof(*parents)) &&
        parents->geometry[0] && parents->geometry[1] && parents->dna[0] && parents->dna[1];
}
static BOOL native_kind(unsigned offset, unsigned *kind) {
    uintptr_t pointer;
    char name[6];
    if (offset >= 24u || (offset & 3u) ||
        !word(g_image+g_profile->region_table_rva+offset, &pointer) ||
        !peek(pointer,name,sizeof(name))) return FALSE;
    if (!memcmp(name,"mouth",6)) { *kind=EVENT_CHEEK; return TRUE; }
    if (!memcmp(name,"eyes",5)) { *kind=EVENT_CHEEKBONES; return TRUE; }
    return FALSE;
}
static BOOL capture_draw(const CpuContext *ctx, uintptr_t sp, Pending *out) {
    uint32_t offset, first_length, second_length, rng;
    BYTE option, second_dominant;
    unsigned first_dominant;
    if (ctx->eax > 99u) return FALSE;
    if (g_profile->legacy) {
        uintptr_t bp=ctx->ebp;
        if (bp < 0x48u || bp > UINTPTR_MAX-0x20u || sp > UINTPTR_MAX-0x120u ||
            bp != sp+0x120u || !word(bp+0x14u,&offset) ||
            !word(bp-0x38u,&first_length) || !word(bp-0x48u,&second_length) ||
            !peek(bp+0x20u,&option,1) || !word(bp-0x40u,&rng)) return FALSE;
        out->frame=bp+4u;
        first_dominant=ctx->esi < first_length;
        second_dominant=(BYTE)(ctx->edi < second_length);
    } else {
        if (sp > UINTPTR_MAX-0x120u || !peek(sp+0x13u,&second_dominant,1) ||
            !peek(sp+0x120u,&option,1) || !word(sp+0x60u,&rng)) return FALSE;
        offset=ctx->esi; out->frame=sp+0x104u;
        first_dominant=(ctx->ebx & 255u)!=0;
    }
    if (!native_kind(offset,&out->kind) ||
        !rng || !peek(rng,&offset,sizeof(offset))) return FALSE;
    out->rng=rng;
    out->special=option && !first_dominant && second_dominant;
    out->ready=1;
    return TRUE;
}

static void trace_event_flags(CpuContext *ctx, unsigned kind, unsigned allow_random) {
    DWORD old_error=GetLastError();
    int old_errno=errno;
    uintptr_t sp=ctx->saved_esp+4u;
    ThreadSlot *slot;
    Pending pending={0};
    ParentFrame current;
    uint32_t original, seed, draw, source;
    SIZE_T copied=0;
    DWORD thread=GetCurrentThreadId();
    if (!g_enabled || !g_profile || kind >= HOOK_COUNT) goto done;
    if (kind==EVENT_BEGIN) {
        BOOL valid=parents_at(sp,&current);
        EnterCriticalSection(&g_lock);
        slot=thread_slot(thread,valid);
        if (slot) {
            slot->frame=sp;
            slot->eligible=valid;
            slot->pending.ready=0;
            if (valid) slot->parents=current;
        }
        LeaveCriticalSection(&g_lock);
        goto done;
    }
    if (kind==EVENT_DRAW) {
        BOOL valid=capture_draw(ctx,sp,&pending);
        EnterCriticalSection(&g_lock);
        slot=thread_slot(thread,FALSE);
        if (slot) {
            slot->pending.ready=0;
            if (valid && slot->eligible && slot->frame==pending.frame &&
                peek(pending.frame+4u,&current,sizeof(current.geometry)) &&
                !memcmp(current.geometry,slot->parents.geometry,sizeof(current.geometry))) {
                pending.parents=slot->parents;
                slot->pending=pending;
            }
        }
        LeaveCriticalSection(&g_lock);
        goto done;
    }
    EnterCriticalSection(&g_lock);
    slot=thread_slot(thread,FALSE);
    if (slot && slot->pending.ready) {
        pending=slot->pending;
        slot->pending.ready=0;
    }
    LeaveCriticalSection(&g_lock);
    if (!pending.ready || pending.kind!=kind || !allow_random) goto done;
    /* Shared INI. A linked row keeps the game's chosen source even when
     * operating without the dialog, including supported CAS calls. */
    if (!settings.split[kind == EVENT_CHEEKBONES ? 1u : 0u]) goto done;
    if (g_profile->legacy) {
        if (sp > UINTPTR_MAX-0x128u || sp+0x128u!=pending.frame ||
            ctx->ebp > UINTPTR_MAX-4u || ctx->ebp+4u!=pending.frame) goto done;
    } else if (sp > UINTPTR_MAX-0x108u || sp+0x108u!=pending.frame) goto done;
    /* Legacy reuses both DNA argument slots for its loop/source locals.
     * Eligibility was checked at BEGIN, before either slot was overwritten. */
    if ((g_profile->legacy ?
            (!peek(pending.frame+4u,&current,sizeof(current.geometry)) ||
             memcmp(current.geometry,pending.parents.geometry,sizeof(current.geometry))) :
            (!parents_at(pending.frame,&current) || memcmp(&current,&pending.parents,sizeof(current)))) ||
        !word(sp,&original) || original>1u || !word(pending.rng,&seed)) goto done;
    /* Use the same native RNG instance and range as the original six draws.
     * The lock is not held across a game call. The pending record is consumed. */
    draw=((NativeRandom)(g_image+g_profile->rng_rva))((void *)pending.rng,100u);
    if (draw>99u) goto done;
    source=pending.special ? draw>66u : draw<50u;
    if (source!=original) {
        if (!WriteProcessMemory(GetCurrentProcess(),(void *)sp,&source,sizeof(source),&copied) || copied!=sizeof(source)) {
            if (InterlockedIncrement(&g_write_failures)==1)
                line("ARGUMENT_WRITE_FAILED: native source retained");
            goto done;
        }
    }
done:
    errno=old_errno;
    SetLastError(old_error);
}

void __attribute__((cdecl,noinline,used)) trace_event(CpuContext *ctx, unsigned kind) {
    trace_event_flags(ctx,kind,TRUE);
}

static BOOL signature_matches(const Signature *signature) {
    BYTE actual[32],expected[32];
    if (!signature->size || signature->size>sizeof(actual)) return FALSE;
    memcpy(expected,signature->bytes,signature->size);
    for (unsigned i=0;i+4u<=signature->size;++i) if (signature->reloc & (1u<<i)) {
        uint32_t value;
        memcpy(&value,expected+i,4); value+=(uint32_t)g_image;
        memcpy(expected+i,&value,4);
    }
    return peek(g_image+signature->rva,actual,signature->size) &&
        !memcmp(actual,expected,signature->size);
}
static BOOL __attribute__((noinline,used)) select_profile(void) {
    IMAGE_DOS_HEADER dos;
    IMAGE_NT_HEADERS32 nt;
    g_profile=NULL;
    g_image=(uintptr_t)GetModuleHandleW(NULL);
    if (!peek(g_image,&dos,sizeof(dos)) || dos.e_magic!=IMAGE_DOS_SIGNATURE ||
        dos.e_lfanew<=0 || dos.e_lfanew>0x100000 ||
        !peek(g_image+dos.e_lfanew,&nt,sizeof(nt)) || nt.Signature!=IMAGE_NT_SIGNATURE ||
        nt.FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt.OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC) return FALSE;
    for (unsigned i=0;i<PROFILE_COUNT;++i) if (nt.FileHeader.TimeDateStamp==g_profiles[i].timestamp &&
        nt.OptionalHeader.SizeOfImage==g_profiles[i].image_size) {
        g_profile=&g_profiles[i]; return TRUE;
    }
    return FALSE;
}
static BOOL __attribute__((noinline,used)) supported_image(void) {
    if (!g_profile) return FALSE;
    for (unsigned i=0;i<HOOK_COUNT;++i)
        if (!signature_matches(&g_profile->probes[i])) return FALSE;
    for (unsigned i=0;i<g_profile->guard_count;++i)
        if (!signature_matches(&g_profile->guards[i])) return FALSE;
    return TRUE;
}

static unsigned __cdecl bridge_reserve(uintptr_t image, uint32_t timestamp, uint32_t image_size) {
    LONG mode=InterlockedCompareExchange(&g_mode,MODE_STARTING,MODE_STARTING);
    if (mode==MODE_STARTING) return FACE_BRIDGE_NOT_READY;
    if (mode!=MODE_WAITING || !g_profile || image!=g_image ||
        timestamp!=g_profile->timestamp || image_size!=g_profile->image_size)
        return FACE_BRIDGE_REFUSED;
    if (InterlockedCompareExchange(&g_mode,MODE_RESERVED,MODE_WAITING)!=MODE_WAITING)
        return FACE_BRIDGE_REFUSED;
    /* Validate native RNG/interfaces before the coordinator patches anything. */
    if (!supported_image()) {
        InterlockedExchange(&g_mode,MODE_FAILED);
        line("BRIDGE_SIGNATURE_MISMATCH: no automatic inheritance activated");
        return FACE_BRIDGE_REFUSED;
    }
    line("BRIDGE_RESERVED: Genesis coordinator owns all face hooks");
    return FACE_BRIDGE_RESERVED;
}
static void __cdecl bridge_finish(unsigned active) {
    if (InterlockedCompareExchange(&g_mode,active ? MODE_DELEGATED : MODE_FAILED,
                                  MODE_RESERVED)!=MODE_RESERVED) return;
    InterlockedExchange(&g_enabled,active!=0);
    line(active ? "ACTIVE: Genesis bridge; 0 own hooks; explicit choices take priority; CAS automatic"
                : "BRIDGE_ABORTED: Genesis installation failed; no automatic hooks activated");
}
static void __cdecl bridge_event(void *context, unsigned kind, unsigned allow_random) {
    if (g_mode==MODE_DELEGATED && context && kind<HOOK_COUNT)
        trace_event_flags((CpuContext *)context,kind,allow_random);
}
__declspec(dllexport) const FaceBridgeApi *__cdecl GenesisIndependentFaceBridgeV1(void) {
    static const FaceBridgeApi api={sizeof(FaceBridgeApi),FACE_BRIDGE_ABI,
        bridge_reserve,bridge_finish,bridge_event};
    return &api;
}
static void open_log(void) {
    wchar_t path[MAX_PATH];
    static const wchar_t name[]=L"MishkaMidsummer_IndependentFaceInheritance.log";
    DWORD count=GetTempPathW(MAX_PATH,path);
    if (!count || count>=MAX_PATH || count+sizeof(name)/sizeof(name[0])>MAX_PATH) return;
    memcpy(path+count,name,sizeof(name));
    g_log=CreateFileW(path,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
}
static BOOL conflicting_module(void) {
    static const wchar_t *const names[]={
        L"MishkaMidsummer_Genesis_FacialCustomization_UC.asi",
        L"MishkaMidsummer_Genesis_FacialCustomization_EA_Legacy.asi",
        L"MishkaMidsummer_GenesisTrace_UC.asi",
        L"MishkaMidsummer_Genesis_EA_Legacy.asi"
    };
    for (unsigned i=0;i<sizeof(names)/sizeof(names[0]);++i)
        if (GetModuleHandleW(names[i])) return TRUE;
    return FALSE;
}
static int claim_coordinator(void) {
    wchar_t name[]=L"Local\\MishkaMidsummer_IndependentFaceInheritance_v010_00000000";
    static const wchar_t digits[]=L"0123456789abcdef";
    DWORD pid=GetCurrentProcessId(),error;
    unsigned offset=sizeof(name)/sizeof(name[0])-9u;
    for (unsigned i=0;i<8u;++i) name[offset+i]=digits[(pid>>(28u-4u*i))&15u];
    g_coordinator=CreateMutexW(NULL,FALSE,name); error=GetLastError();
    if (!g_coordinator) return -1;
    if (error==ERROR_ALREADY_EXISTS) { CloseHandle(g_coordinator);g_coordinator=NULL;return 0; }
    return 1;
}
static DWORD WINAPI initialize(void *unused) {
    HMODULE pinned;
    MH_STATUS status;
    BYTE prepared[HOOK_COUNT]={0};
    void *detours[HOOK_COUNT]={hook_draw,hook_cheek,hook_cheekbones,hook_begin};
    DWORD started;
    int owner;
    (void)unused;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        (LPCWSTR)(uintptr_t)&initialize,&pinned)) return 0;
    open_log();line("MishkaMidsummer Independent Face Inheritance " VERSION);
    if (!select_profile()) { InterlockedExchange(&g_mode,MODE_FAILED);line("UNSUPPORTED_IMAGE: no hooks installed");return 0; }
    owner=claim_coordinator();
    if (owner<=0) { InterlockedExchange(&g_mode,MODE_FAILED);line(owner ? "COORDINATOR_FAILED" : "DUPLICATE_COPY: another worker owns the hooks");return 0; }
    genesis_settings_load();
    line("INI split_mouth_cheeks=%u split_eyes_cheekbones=%u",settings.split[0],settings.split[1]);
    InitializeCriticalSection(&g_lock);
    InterlockedExchange(&g_mode,MODE_WAITING);
    line("PROFILE: %s; automatic cheeks and cheekbones; two-parent frames; CAS included",g_profile->name);
    /* Same discovery grace as Genesis, outside DllMain. Reservation wins
     * atomically over standalone installation in either worker start order. */
    Sleep(20000);
    if (g_mode!=MODE_WAITING) return 0;
    if (conflicting_module()) {
        line("WAITING_FOR_GENESIS_BRIDGE: no own hooks; matching Genesis compatibility build required");
        return 0;
    }
    if (!settings.split[0] && !settings.split[1]) {
        line("Both regions linked. No standalone hooks required.");
        return 0;
    }
    if (InterlockedCompareExchange(&g_mode,MODE_INSTALLING,MODE_WAITING)!=MODE_WAITING) return 0;
    started=GetTickCount();
    while (!supported_image() && (DWORD)(GetTickCount()-started)<120000u) Sleep(250);
    if (!supported_image()) { InterlockedExchange(&g_mode,MODE_FAILED);line("SIGNATURE_MISMATCH: unsupported or already patched face code; no hooks installed");return 0; }
    status=MH_Initialize();
    if (status!=MH_OK) { InterlockedExchange(&g_mode,MODE_FAILED);line("MINHOOK_INIT_FAILED status=%u",(unsigned)status);return 0; }
    for (unsigned i=0;i<HOOK_COUNT;++i) {
        status=MH_CreateHook((void *)(g_image+g_profile->probes[i].rva),detours[i],&g_trampolines[i]);
        if (status!=MH_OK) goto failed;
        prepared[i]=1;
        status=MH_QueueEnableHook((void *)(g_image+g_profile->probes[i].rva));
        if (status!=MH_OK) goto failed;
    }
    InterlockedExchange(&g_enabled,1);
    status=MH_ApplyQueued();
    if (status==MH_OK) { InterlockedExchange(&g_mode,MODE_STANDALONE);line("ACTIVE: 4 hooks; independent native rolls; no UI; no save-format changes");return 0; }
failed:
    InterlockedExchange(&g_enabled,0);
    InterlockedExchange(&g_mode,MODE_FAILED);
    for (unsigned i=0;i<HOOK_COUNT;++i) if (prepared[i]) {
        MH_DisableHook((void *)(g_image+g_profile->probes[i].rva));
        MH_RemoveHook((void *)(g_image+g_profile->probes[i].rva));
    }
    MH_Uninitialize();
    line("HOOK_INSTALLATION_FAILED status=%u; no active hooks",(unsigned)status);
    return 0;
}
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID reserved) {
    (void)reserved;
    if (reason==DLL_PROCESS_ATTACH) {
        HANDLE worker;
        g_instance=instance;
        DisableThreadLibraryCalls(instance);
        worker=CreateThread(NULL,0,initialize,NULL,0,NULL);
        if (worker) CloseHandle(worker);
    }
    return TRUE;
}

/* Offsets for offline execution of this exact binary. Only the documented
 * V1 compatibility entry point is exported. */
static const uintptr_t replay_map[] __attribute__((used))={
    0x4d4d5250u,0x35697641u,(uintptr_t)&g_image,(uintptr_t)&g_enabled,
    (uintptr_t)select_profile,(uintptr_t)supported_image,(uintptr_t)&settings,
    (uintptr_t)genesis_settings_load,(uintptr_t)&g_mode,(uintptr_t)trace_event,
    (uintptr_t)initialize,(uintptr_t)MH_Initialize,(uintptr_t)MH_CreateHook,
    (uintptr_t)MH_QueueEnableHook,(uintptr_t)MH_ApplyQueued
};
