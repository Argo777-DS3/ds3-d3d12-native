// Startup phases: Start, Views, the CPU resource requests, the UI factory and manager, UI texture import, the scene root,
// the resource consumers and the main service and UI steps. Part of game_bootstrap.cpp's single translation unit (the order
// is there): it relies on every earlier part (19_ui_witnesses.inc before it).
#pragma once
#include "19_ui_witnesses.inc"
namespace {
// I-0132 R12h, the window black before our Start (the second part, Thomas 2026-11-12: « le blanc agresse les yeux »): with Start's
// fill below, r12h-page1fr2's desktop captures still showed the game's window white 2.4 s (13.95 s to 16.33 s), from its showing to
// our first step: the game's own start. The module is injected as soon as the process exists (game_bootstrap_ctl, the runner polling
// every 10 ms), ahead of that window (0.58 s ahead in r12h-page1fr3). How DS3 registers and shows its window is not read (its user32 calls are resolved at run
// time; the step review's M1): Setup, right after MH_Initialize, hooks every path we know of, and the rows say which one the game takes:
// user32's RegisterClassExW/A and RegisterClassW/A (the non-Ex calls do not go through the Ex exports): a class whose window procedure
// lies in the game's image registered with a black background (r12h-page1fr3: DS3 registers « FDPclass » through
// RegisterClassExW, its procedure at RVA 0xEF5BD0, a JMP into the protected section, whether it reaches FUN_140EF4D10 not read; its
// brush 6 = COLOR_WINDOW+1, the white), a
// native_window_black_class row each; CreateWindowExW/A (a window made visible) and ShowWindow: such a window of this process,
// top-level and visible, filled black with its class's background black, a native_window_black_early row each; and a window made
// before the hooks blackened at once. Start's first step turns them into pass-throughs (never the window procedure; no MinHook
// freeze at run time). SetWinEventHook was not taken: an in-context hook is removed with the thread that set it (Setup's ends
// early). no-black-window.flag the A/B (neither these hooks nor Start's fill). The game's original brush is a system colour index
// (6), not a GDI object: nothing to delete (the final review's L9).
namespace black_window {
using RegisterExWFn=ATOM(WINAPI*)(const WNDCLASSEXW*);using RegisterExAFn=ATOM(WINAPI*)(const WNDCLASSEXA*);
using RegisterWFn=ATOM(WINAPI*)(const WNDCLASSW*);using RegisterAFn=ATOM(WINAPI*)(const WNDCLASSA*);using ShowFn=BOOL(WINAPI*)(HWND,int);
using CreateWFn=HWND(WINAPI*)(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);
using CreateAFn=HWND(WINAPI*)(DWORD,LPCSTR,LPCSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);
RegisterExWFn register_ex_w_original{};RegisterExAFn register_ex_a_original{};RegisterWFn register_w_original{};RegisterAFn register_a_original{};
ShowFn show_original{};CreateWFn create_w_original{};CreateAFn create_a_original{};
std::atomic<bool> active{};uintptr_t image_end{};
bool InImage(uintptr_t a) noexcept {return a>=image && a<image_end;}
HBRUSH Black() noexcept {return static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));}
void ClassRow(const char* api,const char* name,uintptr_t proc,HBRUSH was) noexcept {
    char row[320]{};sprintf_s(row,"{\"event\":\"native_window_black_class\",\"api\":\"%s\",\"class\":\"%.64s\",\"proc_rva\":\"0x%llX\",\"brush_was\":%llu,\"changed\":%s,\"tick\":%llu}\n",
        api,name,static_cast<unsigned long long>(proc-image),static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(was)),
        was!=Black()?"true":"false",static_cast<unsigned long long>(GetTickCount64()));Log(row);}
void Name(char (&out)[72],const wchar_t* w,const char* a) noexcept {   // a class name or its atom; quotes and controls replaced
    if(w?IS_INTRESOURCE(w):IS_INTRESOURCE(a)){sprintf_s(out,"#%u",unsigned(reinterpret_cast<uintptr_t>(w?static_cast<const void*>(w):a)));return;}
    size_t i=0;for(;i<64;++i){const unsigned c=w?unsigned(w[i]):static_cast<unsigned char>(a[i]);if(!c)break;out[i]=(c<32 || c>126 || c=='"' || c=='\\')?'?':char(c);}out[i]=0;}
// The four registrations: a game class (its procedure in the image) registered with a black background, the rest untouched.
template<class Class,class Fn> ATOM Register(const char* api,Fn original,const Class* c,const wchar_t* w,const char* a) {
    if(!active.load(std::memory_order_acquire) || !c || !InImage(reinterpret_cast<uintptr_t>(c->lpfnWndProc)))return original(c);
    Class copy=*c;copy.hbrBackground=Black();char name[72]{};Name(name,w,a);ClassRow(api,name,reinterpret_cast<uintptr_t>(c->lpfnWndProc),c->hbrBackground);
    return original(&copy);}
ATOM WINAPI RegisterExW(const WNDCLASSEXW* c) {
    if(c && c->cbSize<sizeof(WNDCLASSEXW))return register_ex_w_original(c);
    return Register("RegisterClassExW",register_ex_w_original,c,c?c->lpszClassName:nullptr,nullptr);}
ATOM WINAPI RegisterExA(const WNDCLASSEXA* c) {
    if(c && c->cbSize<sizeof(WNDCLASSEXA))return register_ex_a_original(c);
    return Register("RegisterClassExA",register_ex_a_original,c,nullptr,c?c->lpszClassName:"");}
ATOM WINAPI RegisterW(const WNDCLASSW* c) {return Register("RegisterClassW",register_w_original,c,c?c->lpszClassName:nullptr,nullptr);}
ATOM WINAPI RegisterA(const WNDCLASSA* c) {return Register("RegisterClassA",register_a_original,c,nullptr,c?c->lpszClassName:"");}
// The game's window: this process's, top-level, its class's procedure in the game's image (an ANSI class read through the A call:
// the W call gives a CallProc handle; the step review's L2).
bool Ours(HWND hwnd) noexcept {
    DWORD pid{};if(!hwnd || !GetWindowThreadProcessId(hwnd,&pid) || pid!=GetCurrentProcessId() || GetAncestor(hwnd,GA_ROOT)!=hwnd)return false;
    return InImage(static_cast<uintptr_t>(IsWindowUnicode(hwnd)?GetClassLongPtrW(hwnd,GCLP_WNDPROC):GetClassLongPtrA(hwnd,GCLP_WNDPROC)));}
// The window's title bar dark (the coordinator, 2026-11-12 07:57: in windowed mode the light theme's white bar stayed; Windows 11's
// DWMWA_USE_IMMERSIVE_DARK_MODE, 20; an older Windows 10 refuses it: ignored, its HRESULT in the rows).
HRESULT Dark(HWND hwnd) noexcept {const BOOL on=TRUE;return DwmSetWindowAttribute(hwnd,20,&on,sizeof(on));}
// A window's class background black, its title bar dark and its client filled black (GDI into DWM's redirection surface, no message
// loop needed); shared with Start's fill below. Its client size in *client, the title bar's HRESULT in *dark.
bool Blacken(HWND hwnd,RECT* client,HRESULT* dark) noexcept {
    SetClassLongPtrW(hwnd,GCLP_HBRBACKGROUND,reinterpret_cast<LONG_PTR>(Black()));*dark=Dark(hwnd);
    bool filled=false;
    if(IsWindowVisible(hwnd) && GetClientRect(hwnd,client)){if(const HDC dc=GetDC(hwnd)){filled=FillRect(dc,client,Black())!=0;GdiFlush();ReleaseDC(hwnd,dc);}}
    return filled;}
// The game's window: its class's background black, visible or not (a class registered white before the hooks; the final review's
// L3), and its client filled black when visible (every showing while the hooks are active: a splash shown first does not hide the
// main window's; the step review's L5); a row when filled.
void Fill(HWND hwnd,const char* at) noexcept {
    if(!Ours(hwnd))return;
    RECT client{};HRESULT dark{};const bool filled=Blacken(hwnd,&client,&dark);
    if(!filled)return;
    char row[256]{};sprintf_s(row,"{\"event\":\"native_window_black_early\",\"at\":\"%s\",\"filled\":%s,\"width\":%ld,\"height\":%ld,\"dark_title\":\"0x%08lX\",\"tick\":%llu}\n",
        at,filled?"true":"false",client.right,client.bottom,static_cast<unsigned long>(dark),static_cast<unsigned long long>(GetTickCount64()));Log(row);}
BOOL WINAPI Show(HWND hwnd,int command) {
    // The class's background black before the showing erases it (the final review's L3), the client filled after it.
    if(active.load(std::memory_order_acquire) && command!=SW_HIDE && Ours(hwnd)){SetClassLongPtrW(hwnd,GCLP_HBRBACKGROUND,reinterpret_cast<LONG_PTR>(Black()));Dark(hwnd);}
    const BOOL was=show_original(hwnd,command);
    if(active.load(std::memory_order_acquire) && command!=SW_HIDE)Fill(hwnd,"show");
    return was;}
HWND WINAPI CreateW(DWORD ex,LPCWSTR cls,LPCWSTR title,DWORD style,int x,int y,int w,int h,HWND parent,HMENU menu,HINSTANCE instance,LPVOID param) {
    const HWND made=create_w_original(ex,cls,title,style,x,y,w,h,parent,menu,instance,param);
    if(made && active.load(std::memory_order_acquire))Fill(made,"create");
    return made;}
HWND WINAPI CreateA(DWORD ex,LPCSTR cls,LPCSTR title,DWORD style,int x,int y,int w,int h,HWND parent,HMENU menu,HINSTANCE instance,LPVOID param) {
    const HWND made=create_a_original(ex,cls,title,style,x,y,w,h,parent,menu,instance,param);
    if(made && active.load(std::memory_order_acquire))Fill(made,"create");
    return made;}
// Setup, right after MH_Initialize (native runs, unless no-black-window.flag). A hook created but not enabled is removed at once (the
// step review's L3: else Setup's MH_EnableHook(MH_ALL_HOOKS) would retry it and a second refusal stop the start); a refused hook is
// named in the install row and the start goes on.
void Install() noexcept {
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    image_end=image+reinterpret_cast<const IMAGE_NT_HEADERS64*>(image+dos->e_lfanew)->OptionalHeader.SizeOfImage;
    const HMODULE user32=GetModuleHandleW(L"user32.dll");int hooked=0;char refused[160]{};
    const auto hook=[&](const char* name,void* detour,void** original){
        void* target=user32?reinterpret_cast<void*>(GetProcAddress(user32,name)):nullptr;bool ok=false;
        if(target && MH_CreateHook(target,detour,original)==MH_OK){if(MH_EnableHook(target)==MH_OK)ok=true;else MH_RemoveHook(target);}
        if(ok)++hooked;else{strcat_s(refused,refused[0]?",":"");strcat_s(refused,name);}};
    active.store(true,std::memory_order_release);
    hook("RegisterClassExW",reinterpret_cast<void*>(&RegisterExW),reinterpret_cast<void**>(&register_ex_w_original));
    hook("RegisterClassExA",reinterpret_cast<void*>(&RegisterExA),reinterpret_cast<void**>(&register_ex_a_original));
    hook("RegisterClassW",reinterpret_cast<void*>(&RegisterW),reinterpret_cast<void**>(&register_w_original));
    hook("RegisterClassA",reinterpret_cast<void*>(&RegisterA),reinterpret_cast<void**>(&register_a_original));
    hook("CreateWindowExW",reinterpret_cast<void*>(&CreateW),reinterpret_cast<void**>(&create_w_original));
    hook("CreateWindowExA",reinterpret_cast<void*>(&CreateA),reinterpret_cast<void**>(&create_a_original));
    hook("ShowWindow",reinterpret_cast<void*>(&Show),reinterpret_cast<void**>(&show_original));
    // A window the game made before these hooks (the injection racing its start): black now.
    int existing=0;EnumWindows([](HWND hwnd,LPARAM count)->BOOL{if(Ours(hwnd)){++*reinterpret_cast<int*>(count);Fill(hwnd,"install");}return TRUE;},reinterpret_cast<LPARAM>(&existing));
    char row[288]{};sprintf_s(row,"{\"event\":\"native_window_black_install\",\"hooks\":%d,\"refused\":\"%s\",\"existing_windows\":%d,\"tick\":%llu}\n",hooked,refused,existing,
        static_cast<unsigned long long>(GetTickCount64()));Log(row);}
void Stop() noexcept {active.store(false,std::memory_order_release);}
}  // namespace black_window
void __fastcall Start(void* step) noexcept {
    const auto call=InterlockedIncrement64(&control->phase_calls);
    if(control->mode==bootstrap::Mode::Reference) {
        if(call<=8) Observe(step,"start","enter");
        start_original(step);
        if(call<=8) Observe(step,"start","leave");
        return;
    }
    try {
        if(control->stop) { Close(); return; }
        if(call<=8) Observe(step,"native_start","enter");
        if(!opened) {
            LARGE_INTEGER start_entered{};QueryPerformanceCounter(&start_entered);   // R12h: native_window_black's time from here
            // Early attachment alone does not prove that original GPU creation
            // has not happened. Authenticate the actual initial callback state.
            int32_t current{},progress{}; uintptr_t lower{},table{},callback{};
            const auto receiver=reinterpret_cast<uintptr_t>(step);
            if(!Read(receiver+0x50,&current,4) || !Read(receiver+0x54,&progress,4) ||
               !Read(image+0x4961AB0,&lower,8) || !Read(receiver+0x10,&table,8) ||
               current<0 || current>=19 || progress!=current || lower ||
               !Read(table+static_cast<uintptr_t>(current)*16,&callback,8) || callback!=image+0xD59D40) {
                Refuse("native_entry_not_pristine");
            }
            // D56E90's first operation initializes CPU resource registry locks.
            // Source-qualified D6EB00 contains no device/resource construction.
            reinterpret_cast<void(__fastcall*)()>(image+0xD6EB00)();
            Log("{\"event\":\"cpu_registry_locks_initialized\"}\n");
            frame::window::WindowSnapshot w{};
            if(!frame::window::SnapshotWindow(reinterpret_cast<void*>(image),0,w)) { Refuse("real_window_unavailable"); }
            owner_thread=GetCurrentThreadId();
            char row[320]{}; sprintf_s(row,"{\"event\":\"native_window\",\"hwnd\":%llu,\"thread\":%lu,"
                "\"window_thread\":%lu,\"width\":%u,\"height\":%u}\n",
                static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(w.hwnd)),owner_thread,w.window_thread_id,
                w.client_width,w.client_height); Log(row);
            // I-0132 R12h (Thomas, 2026-11-12: « le blanc agresse les yeux »): start-732bb5ed5's desktop captures showed the game's
            // window white from 18.25 s to 28.05 s, before any logo: its client never painted until our first Present, this Start
            // holding the window's thread (no messages) about 7 s (renderer.Start: the device, Streamline). Here, once, on the window's
            // own thread and before the swap chain: the class's background black and the client filled black (GDI draws into DWM's
            // redirection surface without a message loop; the flip-model chain replaces it at its first Present). The game's own
            // start before this Start: black_window's early hooks (above); this fill the fallback when a hook was refused or lost the
            // race (the final review's L4). no-black-window.flag the A/B.
            black_window::Stop();   // the early hooks pass-throughs from here (above)
            if(!ModuleFlag(L"no-black-window.flag")){
                RECT client{};HRESULT dark{};const bool filled=black_window::Blacken(w.hwnd,&client,&dark);
                const bool classed=reinterpret_cast<HBRUSH>(GetClassLongPtrW(w.hwnd,GCLP_HBRBACKGROUND))==black_window::Black();
                LARGE_INTEGER now{},frequency{};QueryPerformanceCounter(&now);QueryPerformanceFrequency(&frequency);char black_row[224]{};
                sprintf_s(black_row,"{\"event\":\"native_window_black\",\"filled\":%s,\"class\":%s,\"width\":%ld,\"height\":%ld,\"dark_title\":\"0x%08lX\",\"ms\":%.2f}\n",filled?"true":"false",classed?"true":"false",
                    client.right,client.bottom,static_cast<unsigned long>(dark),double(now.QuadPart-start_entered.QuadPart)*1000.0/double(frequency.QuadPart));Log(black_row);}
            else Log("{\"event\":\"native_window_black\",\"off\":true}\n");
            {
                std::lock_guard<std::mutex> submission(gpu_submissions);
                // I-0082 (I-0080 lead G1, replacing 1118's no-debug-layer.flag): the D3D12 validation layer only on request,
                // debug-layer.flag next to this module (the runner places it unless -NoDebugLayer, recorded in its baseline), or
                // gpu-validation.flag (runner -GpuValidation), which adds GPU-based validation to it. Play and measurement runs
                // place neither; a PC without the Windows Graphics Tools starts without the layer (DeviceQueues::Open).
                // I-0117 T7: never with PIX's GPU capturer (pix-capture.flag): right after a capture the layer reported acceleration
                // structures in the pooled heaps as unbacked on calls the module was not making then (i117-t5j, i117-t7, i117-t7b: an
                // EmitRaytracingAccelerationStructurePostbuildInfo, then a CopyRaytracingAccelerationStructure with no compaction pending;
                // INFERRED the capturer's, saving the structures), a fault no run without PIX shows.
                const bool pix_capture=ModuleFlag(L"pix-capture.flag");
                gpu_based_validation=!pix_capture && ModuleFlag(L"gpu-validation.flag");
                const bool debug_layer=!pix_capture && (gpu_based_validation || ModuleFlag(L"debug-layer.flag"));
                // A layer asked for beside it (a flag left by a killed run) is refused before the device, not dropped unseen.
                if(pix_capture && (ModuleFlag(L"debug-layer.flag") || ModuleFlag(L"gpu-validation.flag")))Refuse("debug_layer_with_pix_capture");
                device_removal_data=!ModuleFlag(L"no-dred.flag");   // I-0082: DRED breadcrumbs unless no-dred.flag (A/B)
                // D3D12 review R15 (phase A): measure.flag next to this module (placed and removed by the runner) takes the
                // development witnesses out of the frame path: no periodic readback, one frame row per pacing window.
                measure_run=ModuleFlag(L"measure.flag");
                Log(measure_run?"{\"event\":\"native_measure_run\",\"witness_diagnostics\":false}\n":"{\"event\":\"native_measure_run\",\"witness_diagnostics\":true}\n");
                {
                    collect_no_profile=ModuleFlag(L"no-kprofile.flag");
                    native_model_records_disabled=ModuleFlag(L"no-model-records.flag");   // C7-2 A/B
                    Log(native_model_records_disabled?"{\"event\":\"native_model_records_mode\",\"enabled\":false}\n":"{\"event\":\"native_model_records_mode\",\"enabled\":true,\"revalidation_period\":512}\n");
                    native_kept_draws_disabled=ModuleFlag(L"no-persistent-draws.flag");   // C4-2 A/B
                    native_state_reuse_disabled=ModuleFlag(L"no-state-reuse.flag");   // I-0090 A/B
                    native_prepare_chunks_disabled=ModuleFlag(L"no-prepare-chunks.flag");   // I-0075 A/B
                    native_output_follow_disabled=ModuleFlag(L"no-output-follow.flag");   // I-0076 A/B
                    native_display_cycle=ModuleFlag(L"display-cycle.flag") && WitnessToolsAllowed();   // I-0076 test; a bounded run's alone (I-0148 « Next » 4's step review L3)
                    {const bool graph_shadow=ModuleFlag(L"graph-shadow.flag");   // phase E E2
                     // D-0171: the frame graph drives the barriers by default (E3, its shadow included); hand-barriers.flag (runner
                     // -HandBarriers) keeps the hand-written ones.
                     const bool frame_graph=!ModuleFlag(L"hand-barriers.flag");
                        renderer.SetGraphShadow(graph_shadow);renderer.SetFrameGraph(frame_graph);
                        char graph_row[160]{};sprintf_s(graph_row,"{\"event\":\"native_graph_shadow\",\"enabled\":%s,\"executor\":%s}\n",
                            graph_shadow || frame_graph?"true":"false",frame_graph?"true":"false");Log(graph_row);}
                    char mode_row[256]{};sprintf_s(mode_row,"{\"event\":\"native_collect_mode\",\"no_profile\":%s}\n",
                        collect_no_profile?"true":"false");Log(mode_row);}
                {
                    // D3D12 phase D cD6, the default since the frames-in-flight workstream (Thomas, 2026-10-18): two frame slots,
                    // the CPU records frame N+1 while the GPU runs frame N; one-frame-slot.flag (runner -OneFrameSlot) keeps one.
                    const bool in_flight=!ModuleFlag(L"one-frame-slot.flag");renderer.SetFrameSlots(in_flight?2:1);
                    renderer.SetDeferredRelease(!ModuleFlag(L"inline-retire.flag"));   // I-0090: the frame's holders released off the render worker (A/B)
                    frame_store::Shared().Keep(!ModuleFlag(L"no-frame-store.flag"));   // I-0091: the collect's arrays on kept blocks (A/B)
                    Log(in_flight?"{\"event\":\"native_frame_ring_requested\",\"slots\":2}\n":"{\"event\":\"native_frame_ring_requested\",\"slots\":1}\n");
                    // D3D12 phase D cD8 (R14a-b), the default with the two slots: three back buffers and a frame-latency waitable
                    // object (maximum latency = the slot count); no-waitable-present.flag (runner -NoWaitablePresent) keeps the
                    // former two-buffer chain.
                    const bool waitable=!ModuleFlag(L"no-waitable-present.flag");renderer.SetPresentation(waitable?3:2,waitable);
                    Log(waitable?"{\"event\":\"native_presentation\",\"buffers\":3,\"waitable\":true}\n":"{\"event\":\"native_presentation\",\"buffers\":2,\"waitable\":false}\n");
                    // R14 cR4 (with cD9): the present pacer by default; legacy-present.flag (runner -DisplayFlags legacy-present)
                    // presents at once with interval 0, as before.
                    // I-0088 P0: original-unlock.flag in a native run presents at once too (the game's rate is raised in BeginFrame).
                    // I-0097 tranche 4 (Thomas, 2026-10-24): vsync-off.flag (the test runs' tool since I-0132 R12f; the launcher writes the key) paces as ever, then presents
                    // with Present(0) on a chain that may tear (his screen's VRR and the driver's V-sync decide).
                    const bool unlock=ModuleFlag(L"original-unlock.flag"),legacy_present=ModuleFlag(L"legacy-present.flag") || unlock;
                    const bool vsync_off=ModuleFlag(L"vsync-off.flag") || !NativeSettings().vsync;   // I-0132 R12b: or the settings' vsync off
                    // I-0132 R12f: the paced chain always allows tearing (where the system does), so the V-sync changes live
                    // (FollowNativeLiveSettings); a Present tears only without it (original-unlock.flag's measure: with it too).
                    renderer.SetPresentPacing(!legacy_present);renderer.SetPresentSync(!vsync_off);renderer.SetPresentTearing(unlock || !legacy_present);renderer.SetPresentTearSynced(unlock);renderer.SetDisplayHolds(ModuleFlag(L"frame-dump.flag"));renderer.SetDisplayClock(NativeDisplayClockRequested());renderer.SetPresentUnpaced(NativeRequestedRate()>0);   // I-0114
                    Log(unlock?"{\"event\":\"native_present_pacing_mode\",\"paced\":false,\"unlock\":true}\n":legacy_present?"{\"event\":\"native_present_pacing_mode\",\"paced\":false}\n":
                        vsync_off?"{\"event\":\"native_present_pacing_mode\",\"paced\":true,\"interval\":1,\"vsync\":false}\n":"{\"event\":\"native_present_pacing_mode\",\"paced\":true,\"interval\":1,\"vsync\":true}\n");
                    Log(NativeSettingsRow().c_str());}   // I-0132 R12b: the settings file's row
                renderer.witness_diagnostics=!measure_run;renderer.gbuffer_pictures=ModuleFlag(L"gbuffer-pictures.flag");kprofile::enabled=measure_run && !collect_no_profile;bootstrap::GameUiSession::SetProfiling(kprofile::enabled);
                {const bool cache=ModuleFlag(L"ui-cache.flag");   // W1 F8a: opt-in ui-cache.flag (runner -DisplayFlags ui-cache) until 04_030 is witnessed
                    bootstrap::GameUiSession::SetUiCache(cache);Log(cache?"{\"event\":\"native_ui_cache\",\"cached_quads\":true}\n":"{\"event\":\"native_ui_cache\",\"cached_quads\":false}\n");}
                // W3: the gamma pass with the original's pinned shaders; no-gamma.flag (runner -DisplayFlags no-gamma) keeps the former
                // path (the frame straight into the back buffer), as does a blob that fails its identity.
                {const bool gamma=!ModuleFlag(L"no-gamma.flag");
                    DisplayBlobs blobs;const bool loaded=gamma && LoadNativeDisplayBlobs(blobs);if(loaded){renderer.SetDisplaySource(std::move(blobs));native_display_source=true;}
                    Log(loaded?"{\"event\":\"native_display_source\",\"gamma\":true}\n":gamma?"{\"event\":\"native_display_source\",\"gamma\":false,\"reason\":\"blob_identity\"}\n":
                        "{\"event\":\"native_display_source\",\"gamma\":false,\"reason\":\"no_gamma_flag\"}\n");}
                // I-0138 tranche 5 (HDR10): what the output is asked.
                renderer.SetHdrOutput(NativeHdrRequest());   // 01_state.inc: the flags, else the settings' rows
                // Fable review (the loading screen's edges at 1920x1080 windowed, Thomas 2026-10-18): the original's buffers and
                // GX target take the engine's size S ([46601E8/EC], the configured resolution, 1920x1080) and DXGI stretches them
                // into a client the desktop clamped to 1920x1061; the native took the client once and fitted the 16:9 movie into
                // it. The output extent is S when the engine has decided one (MENU-TESTS-PREP 4.2 item 1), the client otherwise.
                start_client_width=w.client_width;start_client_height=w.client_height;
                {uint32_t configured[2]{};if(Read(image+0x46601E8,configured,sizeof(configured)) && configured[0]>=320 && configured[1]>=240 && configured[0]<=16384 && configured[1]<=16384 &&
                    (configured[0]!=w.client_width || configured[1]!=w.client_height)){start_width=configured[0];start_height=configured[1];
                    char extent_row[200]{};sprintf_s(extent_row,"{\"event\":\"native_output_extent\",\"configured\":[%u,%u],\"client\":[%u,%u],\"rule\":\"engine size S\"}\n",configured[0],configured[1],w.client_width,w.client_height);Log(extent_row);}
                 else{start_width=w.client_width;start_height=w.client_height;}}
                // I-0084 (lead G3): warp.flag (announced runs) opens the device on WARP, Microsoft's software adapter, the only
                // other vendor's implementation this PC has (Thomas has an NVIDIA card only; AMD and Intel testers come later).
                const bool warp=ModuleFlag(L"warp.flag");
                // I-0097 tranche 3 (Thomas, 2026-10-24 08:32: the screen chosen at launch): display-screen.txt next to the module
                // names a screen by its device name (\\.\DISPLAY2, its first line); the window moves there before its swap chain is
                // made, so the chain is the screen's from its first present (K-0479's lead 2).
                {std::wstring screen;
                    if(const auto file=ModuleSibling(L"display-screen.txt");!file.empty()){
                        std::wifstream in(file);if(in)std::getline(in,screen);while(!screen.empty() && iswspace(screen.back()))screen.pop_back();}
                    if(!screen.empty()){const bool placed=ds3native::PlaceWindowOnScreen(w.hwnd,screen.c_str());RECT moved{};
                        // Final review: a move that changes the client (another DPI scale, a smaller screen) gives the start its new size.
                        if(placed && GetClientRect(w.hwnd,&moved) && moved.right>0 && moved.bottom>0 && (uint32_t(moved.right)!=start_client_width || uint32_t(moved.bottom)!=start_client_height)){
                            if(start_width==start_client_width && start_height==start_client_height){start_width=uint32_t(moved.right);start_height=uint32_t(moved.bottom);}
                            start_client_width=uint32_t(moved.right);start_client_height=uint32_t(moved.bottom);}std::wstring shown=screen.substr(0,32);for(auto& c:shown)if(c==L'\\' || c==L'"' || c<32)c=L'/';char screen_row[200]{};
                        sprintf_s(screen_row,"{\"event\":\"native_display_screen\",\"requested\":\"%ls\",\"placed\":%s,\"refresh_hz\":%u}\n",shown.c_str(),placed?"true":"false",ds3native::RefreshRateOf(w.hwnd));Log(screen_row);}}
                // I-0111 (R1, tranche 4 step 2): unless no-dlss.flag, the renderer gets Streamline's folder (the module's: its signed DLLs travel with the build).
                // I-0132 R12f: frame generation offered (DLSS-G loaded at Streamline's start, unloaded until asked) unless no-fg-offer.flag
                // (the earlier start: DLSS-G only when asked); asked only with a DLSS mode (NativeFrameGenerationWanted).
                if(NativeDlssRequested())renderer.SetUpscaler(ModuleSibling(L""),[](const char* row){Log(row);},NativeFrameGenerationWanted(),!ModuleFlag(L"no-fg-offer.flag"));   // I-0131 R10b
                // I-0132 R11f (Thomas, 2026-11-09 04:48): the device on the Agility SDK 1.620.1 (the module's D3D12 folder, its DLLs linked
                // there by the build); I-0132 R11i (Thomas, 2026-11-10 00:20): by default, its stricter debug layer's pipeline states
                // cleaned (PipelineStore: an unused depth-stencil format dropped), no-agility.flag the test tool (Windows' inbox runtime);
                // WARP and PIX keep the inbox runtime (the step review's L7: never under pix-capture.flag). GPU upload heaps where the
                // device offers them (the inbox runtime does too) unless no-gpu-upload.flag.
                ds3native::agility_sdk_folder=!ModuleFlag(L"no-agility.flag") && !pix_capture && !warp?ModuleSibling(L"D3D12\\"):std::wstring{};
                ds3native::gpu_upload_allowed=!ModuleFlag(L"no-gpu-upload.flag");
                const bool driver_cache_flag=ModuleFlag(L"no-driver-shader-cache.flag"),driver_cache_asked=driver_cache_flag && WitnessToolsAllowed();   // I-0149: a bounded run's test tool (backend.h); refused, its row here; accepted, its row after the device's
                if(driver_cache_flag && !driver_cache_asked)Log("{\"event\":\"native_test_flag\",\"flag\":\"no-driver-shader-cache.flag\",\"on\":false,\"refused\":\"not a bounded run\"}\n");   // I-0149 T7a's final review L2
                ds3native::driver_shader_cache_off=driver_cache_asked;
                renderer.Start(w.hwnd,warp,debug_layer,start_width,start_height);native_game_window.store(w.hwnd);   // I-0132 R11e: the fatal close's window
                if(NativeDlssRequested()){std::string state=renderer.UpscalerState().substr(0,300);for(auto& c:state)if(c=='"' || c=='\\' || c<32)c='\'';
                    char dlss_row[480]{};sprintf_s(dlss_row,"{\"event\":\"native_streamline\",\"state\":\"%s\",\"dlss_ready\":%s,\"frame_generation_requested\":%u,\"frame_generation\":%s}\n",state.c_str(),
                        ds3native::streamline::DlssReady()?"true":"false",NativeFrameGenerationMultiplier(),renderer.FrameGeneration()?"true":"false");Log(dlss_row);}
                if(warp)Log("{\"event\":\"native_warp_adapter\"}\n");
                if(renderer.HdrOutput().request.mode!=ds3native::hdr::Mode::Off)LogNativeHdrOutput("start");   // I-0138 tranche 5: only when asked (an SDR run's journal is unchanged)
                {char layer_row[256]{};sprintf_s(layer_row,"{\"event\":\"native_debug_layer\",\"requested\":%s,\"enabled\":%s,\"gpu_validation\":%s,\"dred\":%s,\"pix_capture\":%s,\"dxgi_debug\":%s}\n",
                    debug_layer?"true":"false",gpu.DebugLayerActive()?"true":"false",gpu.DebugLayerActive() && gpu_based_validation?"true":"false",
                    gpu.RemovalDataActive()?"true":"false",pix_capture?"true":"false",gpu.DxgiDebug()?"true":"false");Log(layer_row);}   // I-0132 R11f: dxgi_debug
                // I-0109 (R0): the device's feature level and what it offers the ray-tracing path; I-0132 R11f: its runtime's SDK version
                // (620: the Agility SDK's), why the Agility SDK was not used (empty when it was), the GPU upload heaps offered and used.
                {const auto& c=gpu.Capabilities();std::string agility=gpu.AgilityFailure().substr(0,160);for(auto& ch:agility)if(ch=='"' || ch=='\\' || ch<32)ch='\'';char caps_row[640]{};
                    sprintf_s(caps_row,"{\"event\":\"native_device_caps\",\"feature_level\":\"%x\",\"shader_model\":\"%x\",\"raytracing_tier\":%d,\"binding_tier\":%d,\"mesh_shader_tier\":%d,\"enhanced_barriers\":%s,\"native_16bit\":%s,\"sdk_version\":%u,\"agility_asked\":%s,\"agility_failure\":\"%s\",\"gpu_upload\":%s,\"gpu_upload_used\":%s}\n",
                        unsigned(c.feature_level),unsigned(c.shader_model),int(c.raytracing),int(c.binding),int(c.mesh),c.enhanced_barriers?"true":"false",c.native_16bit?"true":"false",
                        c.sdk_version,ds3native::agility_sdk_folder.empty()?"false":"true",agility.c_str(),c.gpu_upload?"true":"false",ds3native::gpu_upload_heaps.load()?"true":"false");Log(caps_row);
                    // I-0149: no-driver-shader-cache.flag's answer (backend.h; on when ShaderCacheControl succeeded, its HRESULT beside)
                    if(driver_cache_asked){const long status=ds3native::driver_shader_cache_status.load();char cache_row[200]{};
                        sprintf_s(cache_row,"{\"event\":\"native_test_flag\",\"flag\":\"no-driver-shader-cache.flag\",\"on\":%s,\"hresult\":\"0x%08lX\"}\n",status>=0?"true":"false",
                            static_cast<unsigned long>(status));Log(cache_row);}}
                // I-0109 (R0): one inline ray against one triangle through the bindless heap, before the frames start; it never refuses
                // (a failure only names its step). I-0132 R11e (D-0262, no fallback): always run (no-rt-selftest.flag removed).
                bool rt_usable=gpu.device5 && gpu.Capabilities().raytracing>=D3D12_RAYTRACING_TIER_1_1;
                {const auto t=RunRaytracingSelfTest(gpu,bindless);char rt_row[256]{};
                    sprintf_s(rt_row,"{\"event\":\"native_rt_selftest\",\"ran\":%s,\"passed\":%s,\"stage\":\"%s\",\"hresult\":\"0x%08lX\",\"status\":%u,\"t\":%.4f,\"ms\":%.2f}\n",
                        t.ran?"true":"false",t.passed?"true":"false",t.stage,static_cast<unsigned long>(t.failure),t.status,std::isfinite(t.t)?t.t:-1.0f,t.milliseconds);Log(rt_row);
                    rt_usable=rt_usable && t.passed;}
                // I-0128 R8a: the main view's frame and its traced passes timed on the GPU (rt-gpu-measure.flag, a diagnostic: native_rt_gpu
                // rows every 600 frames).
                if(ModuleFlag(L"rt-gpu-measure.flag")){renderer.rt_gpu_measure=true;Log("{\"event\":\"native_rt_gpu\",\"on\":true}\n");}
                // I-0132 R11d's test tool, read first: R11e's fatal close shows no box in the test runs.
                renderer.rt_fail_magenta=ModuleFlag(L"rt-fail-magenta.flag");
                // I-0117 (R2 T0): the rays' scene, every admitted model's BLAS from here on; the default since I-0125 R6f (Thomas,
                // 2026-11-07 00:48, D-0253: the play sessions traced). I-0132 R11e (D-0262, no fallback): the world is drawn only with the
                // rays (no-rt-scene.flag and its raster world removed); an adapter without DXR 1.1 or a failed self-test closes the game
                // with a message (NativeRtFatal).
                {native_rt_scene.store(rt_usable,std::memory_order_relaxed);
                    if(rt_usable)renderer.SetRtHeap(&bindless);   // I-0117 (R2 T3): the rays' views (the alpha records' buffers and textures)
                    Log(rt_usable?"{\"event\":\"native_rt_scene\",\"on\":true}\n":"{\"event\":\"native_rt_scene\",\"on\":false,\"reason\":\"no_dxr_or_selftest_not_passed\"}\n");
                    if(!rt_usable)renderer.rt_asked=true;   // R11e's step review M4: the main view's frames judged (black), never DS3's lighting
                    if(!rt_usable)NativeRtFatal(!gpu.device5 || gpu.Capabilities().raytracing<D3D12_RAYTRACING_TIER_1_1?
                        "this graphics card or its driver offers no DirectX Raytracing 1.1":"the ray-tracing self-test failed at startup");
                    // I-0117 (R2 T4): rt-view.flag, the control view (a test tool): the rays against the raster depth (native_rt_view rows,
                    // the rt-view pictures).
                    if(rt_usable && ModuleFlag(L"rt-view.flag")){renderer.rt_view=true;Log("{\"event\":\"native_rt_view\",\"on\":true}\n");}
                    // I-0117 R5: the sun's shadow traced in place of the cascades (their casters, atlas and mask layer); on with the
                    // rays since I-0118 (D-0237: no raster shadow kept behind a flag; without the rays' scene the cascades).
                    // rt-shadow-witness.flag a test tool, a bounded run alone (the D-0318 fixes' review L3; the M2 loop below rows it otherwise).
                    if(rt_usable){renderer.rt_shadow=true;renderer.rt_shadow_witness=WitnessToolsAllowed() && ModuleFlag(L"rt-shadow-witness.flag");
                        // I-0144 « Next » 7 (test tools, a bounded run alone, but the foliage pass): which casters stop the grass's traced sun. The row says
                        // which probes apply; the alpha probe acts on the frames with a material table only (rt_shadow.hlsl); the
                        // caster witness (bit 4) writes its code in place of the sun's term (RtSunCasterCode; 254 without a table);
                        // the foliage pass (bit 8, RtSunFoliage, with a material table) replaces the probes' query where it applies (the
                        // right half with bit 16: the alpha probe then on the left half only, which the row does not say).
                        // D-0318 (Thomas, 2026-11-28 22:32): the foliage pass at 0.8 a card (bits 8 and 32) by default, play sessions
                        // included; no-rt-sun-foliage.flag clears it, rt-sun-foliage-half.flag takes 0.5 (test tools, a bounded run).
                        {uint32_t asked=8u|32u;
                            if(WitnessToolsAllowed()){asked=(ModuleFlag(L"rt-sun-skip-near.flag")?1u:0u)|(ModuleFlag(L"rt-sun-skip-alpha.flag")?2u:0u)|
                                (ModuleFlag(L"rt-sun-caster-witness.flag")?4u:0u)|(ModuleFlag(L"no-rt-sun-foliage.flag")?0u:8u)|
                                (ModuleFlag(L"rt-sun-foliage-split.flag")?16u:0u)|(ModuleFlag(L"rt-sun-foliage-half.flag")?0u:32u);}
                            renderer.rt_sun_probe=asked;
                            const uint32_t probe=renderer.rt_sun_probe.load();
                            // The facing witness writes 0.5 (byte 128), one card's share under the half pass too: refused with it (the D-0318
                            // step review's M1); the 0.8 pass's shares never give 128 (bytes 204, 163, 131, 104 and down).
                            if(renderer.rt_shadow_witness && (probe&8u) && !(probe&4u) && !(probe&32u)){renderer.rt_shadow_witness=false;
                                Log("{\"event\":\"native_rt_shadow_witness\",\"on\":false,\"refused\":\"with rt-sun-foliage-half.flag\"}\n");}
                            Log((std::string("{\"event\":\"native_rt_sun_probe\",\"near\":")+((probe&1u)?"true":"false")+",\"alpha\":"+
                                ((probe&2u) && !(probe&4u) && (probe&24u)!=8u?"true":"false")+",\"caster\":"+((probe&4u)?"true":"false")+",\"foliage\":"+
                                ((probe&8u) && !(probe&4u)?((probe&16u)?"\"right half\"":"true"):"false")+",\"foliage_pass\":"+
                                ((probe&8u) && !(probe&4u)?((probe&32u)?"0.8":"0.5"):"null")+"}\n").c_str());}
                        Log(renderer.rt_shadow_witness?"{\"event\":\"native_rt_shadow\",\"on\":true,\"witness\":true}\n":"{\"event\":\"native_rt_shadow\",\"on\":true}\n");}
                    // I-0144 tranche 1, D-0308 (Thomas, 2026-11-26: the traced occlusion by default at the RT level, no raster): the
                    // occlusion term in the original's SSAO place (SceneRenderer::rt_ao) on with the rays, the traced term alone, on the
                    // direct light and the specular ambient (the original's places for its SSAO), never at the PT level (RtAoFrame);
                    // no-rt-ao.flag the frame as before (a runner's A/B; the play launcher places no flag; rt-ao.flag wins over it, the
                    // row's "test" says so). rt-ao.flag the test tools (no option row, no settings entry): the fine term too (rt_ao_test:
                    // both terms by default, the PT level too, as tranche 1 measured them), rt-ao-spec.flag the specular ambient x the term
                    // (without it the specular ambient alone left out: the sun's and the local lights' terms keep it), rt-ao.txt
                    // its tuning (at most kRtAoSettingsBytes read; RtAoSettingsOf keeps the default of any value it refuses), the
                    // keys (rt-ao-keys.flag). The settings before the flag (its release store).
                    // D-0349's final review L1: rt-ao.flag a test tool, a bounded run's or the keys' session's (rt-ao-keys.flag, Thomas at the keyboard, which
                    // needs it: its fixes' step review M-3); a stale file alone in play would leave the PT level's integrator off (20 refuses it beside the flag).
                    const bool ao_asked=ModuleFlag(L"rt-ao.flag"),ao_test=rt_usable && ao_asked && (WitnessToolsAllowed() || ModuleFlag(L"rt-ao-keys.flag"));
                    if(rt_usable && ao_asked && !ao_test)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-ao.flag\",\"on\":false,\"refused\":\"neither a bounded run nor rt-ao-keys.flag\"}\n");
                    if(rt_usable && (ao_test || !ModuleFlag(L"no-rt-ao.flag"))){RtAoSettings ao{};uint32_t taken{};bool file{};
                        if(ao_test){const std::wstring path=ModuleSibling(L"rt-ao.txt");FILE* f{};
                            if(!path.empty() && !_wfopen_s(&f,path.c_str(),L"rb") && f){char text[kRtAoSettingsBytes]{};const size_t n=fread(text,1,sizeof text,f);fclose(f);
                                file=true;taken=RtAoSettingsOf(std::string_view(text,n),ao);}}
                        const bool spec=!ao_test || ModuleFlag(L"rt-ao-spec.flag");if(!ao_test)ao.fine_sample=0.f;renderer.SetRtAoSettings(ao);renderer.rt_ao_test=ao_test;renderer.rt_ao_spec=spec;renderer.rt_ao.store(true,std::memory_order_release);rt_ao_on=true;
                        char ao_row[720]{};sprintf_s(ao_row,"{\"event\":\"native_rt_ao\",\"on\":true,\"test\":%s,\"spec\":%s,\"file\":%s,\"taken\":%u,\"radius\":%g,\"radius_share\":%g,\"strength\":%g,\"power\":%g,"
                            "\"rays\":%u,\"frames\":%u,\"step\":%u,\"fine_sample\":%g,\"fine_scale\":%g,\"fine_offset\":%g,\"fine_base\":%g,\"fine_min\":%g,\"fine_max\":%g,"
                            "\"fade_start\":%g,\"fade_range\":%g,\"given\":%u}\n",ao_test?"true":"false",spec?"true":"false",file?"true":"false",taken,double(ao.radius),double(ao.radius_share),double(ao.strength),
                            double(ao.power),ao.rays,ao.frames,ao.step,double(ao.fine_sample),double(ao.fine_scale),double(ao.fine_offset),double(ao.fine_base),double(ao.fine_min),
                            double(ao.fine_max),double(ao.fade_start),double(ao.fade_range),ao.given);Log(ao_row);}
                    // I-0144 tranche 1 round 2 (test tools): rt-local-cast.flag, every local light casting at the RT level too (the default since D-0318, below)
                    // (SceneRenderer::rt_local_cast); rt-spec-horizon.flag, the specular lobe's samples under the pixel's geometric plane
                    // bringing nothing (rt_spec_horizon). Each latched for its live variant bit (04's parser).
                    if(rt_usable && ModuleFlag(L"rt-local-cast.flag")){renderer.rt_local_cast=true;rt_local_cast_on=true;Log("{\"event\":\"native_rt_local_cast\",\"on\":true}\n");}
                    // D-0318 (Thomas, 2026-11-28 22:32; I-0144 « Next » 4b): rt-local-cast.flag's rule with every surface occluding the local
                    // lights (luminaires apart: 01's NativeLocalAllCasters) by default with the rays, play sessions included;
                    // no-rt-local-all.flag (a test tool, a bounded run alone) gives back the earlier default for a comparison.
                    const bool local_all_back=WitnessToolsAllowed() && ModuleFlag(L"no-rt-local-all.flag");
                    if(rt_usable && !local_all_back){renderer.rt_local_cast=true;rt_local_cast_on=true;rt_local_all_on=true;
                        // D-0318 as Thomas completed it (2026-11-29 06:06, the final review's H1, option 1): the split by default (rt_scene.h
                        // kRtLightsAddedSplit, play sessions included): the surfaces the rule adds carry RtMaskLocalAdded, met over the whole
                        // segment by the visible emitters' lights (Source, AtEmitter, Effect) alone; the free lights, fills and windows
                        // (kRtLightNoAdded) keep the original's casters until their zone's real sources replace them. no-rt-local-split.flag (a
                        // bounded run) gives back every surface for every light. The near, facing and unshadowed diagnostics retired 2026-11-29.
                        const bool split_back=WitnessToolsAllowed() && ModuleFlag(L"no-rt-local-split.flag");
                        if(!split_back){rt_local_split_on=true;renderer.rt_local_added_split=kRtLightsAddedSplit;Log("{\"event\":\"native_rt_local_split\",\"on\":true}\n");
                            // I-0144 tranche 4's rest (01's rt_local_unplaced_original): the effect lights left at the game's point keep the original's
                            // casters, a test tool (a bounded run under the split); its default waits for Thomas's eye on the sheets (CONTRACT « Safety »).
                            rt_local_unplaced_original=WitnessToolsAllowed() && ModuleFlag(L"rt-local-noadded-unplaced.flag");
                            if(rt_local_unplaced_original)Log("{\"event\":\"native_rt_local_unplaced\",\"on\":true,\"test_on\":\"rt-local-noadded-unplaced.flag\"}\n");
                            // D-0350 (Thomas 2026-12-09 05:06): the families by place (01's rt_local_noadded_by_place, place_rules.h's kRtLocalNoAddedPlaces) by default; no-rt-local-place.flag (a bounded run) the way back.
                            {const bool place_back=WitnessToolsAllowed() && ModuleFlag(L"no-rt-local-place.flag");rt_local_noadded_by_place=!place_back;
                                Log(place_back?"{\"event\":\"native_rt_local_place\",\"on\":false,\"test_off\":\"no-rt-local-place.flag\"}\n":"{\"event\":\"native_rt_local_place\",\"on\":true,\"default\":true}\n");}
                            // I-0144 tranche 4's rest: the pools' diagnostic (01's rt_local_noadded_families), a bounded run under the split alone.
                            if(WitnessToolsAllowed()){using ds3light::LightFamily;
                                if(ModuleFlag(L"rt-local-noadded-effect.flag"))rt_local_noadded_families|=1u<<uint32_t(LightFamily::Effect);
                                if(ModuleFlag(L"rt-local-noadded-source.flag"))rt_local_noadded_families|=1u<<uint32_t(LightFamily::Source);
                                if(ModuleFlag(L"rt-local-noadded-atemitter.flag"))rt_local_noadded_families|=1u<<uint32_t(LightFamily::AtEmitter);
                                if(rt_local_noadded_families){const auto on=[](bool b){return b?"true":"false";};char noadded_row[200]{};
                                    sprintf_s(noadded_row,"{\"event\":\"native_rt_local_noadded\",\"effect\":%s,\"source\":%s,\"atemitter\":%s}\n",
                                        on((rt_local_noadded_families>>uint32_t(LightFamily::Effect))&1u),on((rt_local_noadded_families>>uint32_t(LightFamily::Source))&1u),
                                        on((rt_local_noadded_families>>uint32_t(LightFamily::AtEmitter))&1u));Log(noadded_row);}}}
                        else Log("{\"event\":\"native_rt_local_split\",\"on\":false,\"test_off\":\"no-rt-local-split.flag\"}\n");
                        // The pools' diagnostic and the unplaced test tool refused without the split or outside a bounded run, a row for each file present.
                        if(split_back || !WitnessToolsAllowed())for(const wchar_t* name:{L"rt-local-noadded-effect.flag",L"rt-local-noadded-source.flag",L"rt-local-noadded-atemitter.flag",L"rt-local-noadded-unplaced.flag",L"no-rt-local-place.flag"})
                            if(ModuleFlag(name)){std::string flag;for(const wchar_t* c=name;*c;++c)flag.push_back(static_cast<char>(*c));
                                Log(("{\"event\":\"native_test_flag\",\"flag\":\""+flag+"\",\"on\":false,\"refused\":\""+(split_back?"without the split":"not a bounded run")+"\"}\n").c_str());}
                        char all_row[160]{};sprintf_s(all_row,"{\"event\":\"native_rt_local_all\",\"on\":true,\"luminaire_extent\":%g}\n",double(kNativeLuminaireExtent));Log(all_row);}
                    else{Log(local_all_back?"{\"event\":\"native_rt_local_all\",\"on\":false,\"test_off\":\"no-rt-local-all.flag\"}\n":
                            "{\"event\":\"native_rt_local_all\",\"on\":false,\"refused\":\"no rays\"}\n");
                        if(WitnessToolsAllowed() && ModuleFlag(L"no-rt-local-split.flag"))Log("{\"event\":\"native_rt_local_split\",\"on\":false,\"refused\":\"without the local lights' rule\"}\n");
                        for(const wchar_t* name:{L"rt-local-noadded-effect.flag",L"rt-local-noadded-source.flag",L"rt-local-noadded-atemitter.flag",L"rt-local-noadded-unplaced.flag",L"no-rt-local-place.flag"})
                            if(ModuleFlag(name)){std::string flag;for(const wchar_t* c=name;*c;++c)flag.push_back(static_cast<char>(*c));
                                Log(("{\"event\":\"native_test_flag\",\"flag\":\""+flag+"\",\"on\":false,\"refused\":\"without the local lights' rule\"}\n").c_str());}}
                    // D-0318's step review M2: outside a bounded run the defaults' ways back and their diagnostics are not honoured; a row
                    // for each such file present, so that a stale one in a play folder shows in the journal.
                    if(!WitnessToolsAllowed())for(const wchar_t* name:{L"no-rt-local-all.flag",L"no-rt-local-split.flag",L"no-rt-flame-source.flag",L"no-rt-sun-foliage.flag",
                        L"rt-sun-foliage-half.flag",L"rt-sun-foliage-split.flag",L"rt-sun-caster-witness.flag",L"rt-sun-skip-near.flag",L"rt-sun-skip-alpha.flag",
                        L"rt-shadow-witness.flag",L"rt-flame-witness.flag",L"rt-hit-sun-cutscene.flag",L"no-rt-sun-builtin.flag",L"no-rt-hit-builtin.flag",L"no-rt-displace.flag"})
                        if(ModuleFlag(name)){std::string flag;for(const wchar_t* c=name;*c;++c)flag.push_back(static_cast<char>(*c));
                            Log(("{\"event\":\"native_test_flag\",\"flag\":\""+flag+"\",\"on\":false,\"refused\":\"not a bounded run\"}\n").c_str());}
                    // The local lights' diagnostics retired 2026-11-29 (the near, facing and unshadowed tools; no-rt-local-unplaced, the way back of a default not kept; rt-fog.flag and rt-fog-albedo-clamp.flag, D-0320; I-0148's H2 flat tools rt-nrd-flat-hitdist, rt-nrd-flat-hitdist-near and rt-nrd-flat-signal, 2026-12-04, with the GI's paths on NRD's frames; rt-sun-builtin.flag, I-0144 RESULT-15; rt-hit-builtin.flag, D-0361, its rule the default): a stale file beside the module is
                    // not read, in play or in a bounded run; a row for each so that it shows in the journal.
                    for(const wchar_t* name:{L"rt-local-added-near.flag",L"rt-local-added-near-far.flag",L"rt-local-added-emitters.flag",L"rt-local-facing.flag",
                        L"rt-local-facing-flip.flag",L"rt-local-all-unshadowed.flag",L"rt-local-all-maps.flag",L"rt-local-all-objects.flag",
                        L"no-rt-local-unplaced.flag",L"rt-fog.flag",L"rt-fog-albedo-clamp.flag",
                        L"rt-nrd-flat-hitdist.flag",L"rt-nrd-flat-hitdist-near.flag",L"rt-nrd-flat-signal.flag",L"rt-sun-builtin.flag",L"rt-hit-builtin.flag"})
                        if(ModuleFlag(name)){std::string flag;for(const wchar_t* c=name;*c;++c)flag.push_back(static_cast<char>(*c));
                            Log(("{\"event\":\"native_test_flag\",\"flag\":\""+flag+"\",\"on\":false,\"refused\":\"retired\"}\n").c_str());}
                    if(rt_usable && ModuleFlag(L"rt-spec-horizon.flag")){renderer.rt_spec_horizon=true;rt_spec_horizon_on=true;Log("{\"event\":\"native_rt_spec_horizon\",\"on\":true}\n");}
                    // I-0144 tranche 2 step 1 (a test tool, a bounded run alone): rt-baked-ambient.flag, the ambient's witness for a whole run.
                    rt_rays_on=rt_usable;
                    if(ModuleFlag(L"rt-baked-ambient.flag")){
                        if(rt_usable && WitnessToolsAllowed()){renderer.baked_ambient=true;Log("{\"event\":\"native_rt_baked_ambient\",\"on\":true}\n");}
                        else Log("{\"event\":\"native_rt_baked_ambient\",\"on\":false,\"refused\":\"not a bounded run, or no rays\"}\n");}
                    // I-0144 tranche 2 step 2 (a witness, a bounded run alone): rt-fill-witness.flag, every light set's lights 1 to 3 kept on the traced frames, the rays' hits included (renderer.fill_witness).
                    if(ModuleFlag(L"rt-fill-witness.flag")){
                        if(rt_usable && WitnessToolsAllowed()){renderer.fill_witness=true;Log("{\"event\":\"native_rt_fill_witness\",\"on\":true}\n");}
                        else Log("{\"event\":\"native_rt_fill_witness\",\"on\":false,\"refused\":\"not a bounded run, or no rays\"}\n");}
                    // I-0144 5h (a test tool, a bounded run with the rays; Thomas 2026-12-01 00:36, the flat look): rt-fill-traced.flag, the fills D-0262 takes out drawn
                    // again as traced sources (the renderer's rt_fill_traced: rt_lights.hlsl's `fills`); not with rt-fill-witness.flag (the fills kept in the raster).
                    if(ModuleFlag(L"rt-fill-traced.flag")){const char* refused=!WitnessToolsAllowed()?"not a bounded run":!rt_usable?"no rays":renderer.fill_witness.load()?"rt-fill-witness":nullptr;
                        renderer.rt_fill_traced=!refused;char fill_row[160]{};sprintf_s(fill_row,"{\"event\":\"native_rt_fill_traced\",\"on\":%s%s%s%s}\n",refused?"false":"true",
                            refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(fill_row);
                        // Its diagnostic: rt-fill-traced-open.flag beside it draws the same fills without their rays (the pass told from the rays).
                        if(!refused && ModuleFlag(L"rt-fill-traced-open.flag")){renderer.rt_fill_open=true;Log("{\"event\":\"native_rt_fill_traced_open\",\"on\":true}\n");}}
                    // The final review's L3: rt-fill-traced-open.flag present without an accepted rt-fill-traced (alone, or outside a bounded run) reported, never read.
                    if(!renderer.rt_fill_open && ModuleFlag(L"rt-fill-traced-open.flag"))Log("{\"event\":\"native_rt_fill_traced_open\",\"on\":false,\"refused\":\"without an accepted rt-fill-traced\"}\n");
                    // I-0144 5j, by default since D-0328 (Thomas 2026-12-01 18:42: « Oui », the authored light under cover at 100 %): with the rays the original's authored
                    // light is added back on the main view's traced frames at a dose, the sets' fill lights (lights 1 to 3) and GB4's baked diffuse ambient, the traced
                    // GI composed as before; dose 1 by default, play sessions included. Test tools (a bounded run): rt-cover-light-50.flag the dose 0.5,
                    // no-rt-cover-light.flag none (the way back, D-0262's frame); rt-cover-light-100.flag the dose 1 everywhere (D-0350's places off, its row's "test_full").
                    // Not with rt-fill-witness.flag, rt-baked-ambient.flag nor rt-fill-traced.flag (they would double or contradict it).
                    {const bool tools=WitnessToolsAllowed();const bool asked_off=ModuleFlag(L"no-rt-cover-light.flag"),asked_half=ModuleFlag(L"rt-cover-light-50.flag");
                    const float cover_dose=(asked_off && tools)?0.f:(asked_half && tools)?0.5f:1.f;
                    // Tranche 6's shadowed variant (the coordinator's ask, not part of D-0328; Thomas 2026-12-01 18:50: unshadowed fills are « de la lumière magique »): rt-cover-shadowed.flag beside an accepted
                    // rt-fill-traced.flag (a bounded run) keeps GB4's baked ambient at the dose and takes the fills out of the raster's lighting and the forward rows
                    // (renderer.cover_fills 0), rt-fill-traced's pass drawing them with their rays; without an accepted rt-fill-traced it is refused, the cover as by default.
                    const bool shadowed_asked=ModuleFlag(L"rt-cover-shadowed.flag"),shadowed=shadowed_asked && tools && renderer.rt_fill_traced.load();
                    const char* refused=!rt_usable?"no rays":cover_dose<=0.f?"no-rt-cover-light":
                        (renderer.fill_witness.load() || renderer.baked_ambient.load() || (renderer.rt_fill_traced.load() && !shadowed))?"with rt-fill-witness, rt-baked-ambient or rt-fill-traced":nullptr;
                    // D-0350 (Thomas 2026-12-09 05:06): at the default dose the dose by place (place_rules.h's kRtCoverPlaces: Irithyll and m45 at half), play sessions included;
                    // rt-cover-light-100.flag (a bounded run) the dose 1 everywhere, the way back; a test dose (0.5, 0) holds everywhere.
                    const bool asked_full=ModuleFlag(L"rt-cover-light-100.flag"),by_place=!refused && cover_dose==1.f && !(asked_full && tools);
                    if(!refused){renderer.cover_light.store(cover_dose);renderer.cover_by_place.store(by_place);if(shadowed)renderer.cover_fills.store(0.f);}
                    // I-0144 RESULT-20, D-0355 (the coordinator's choice, delegated by Thomas 2026-12-12 08:47; run i144-g2's border127: the m37 border's one-frame pop is the
                    // cover's step): play's factor by place faded over kRtCoverFadeSeconds (scene_pass.h's cover_fade) by default, play sessions included, wherever the cover
                    // is by place; no-rt-cover-fade.flag (a bounded run) the step, the way back. Its row's "fade" true or false, "fade_off" when the flag holds.
                    const bool fade_off_asked=ModuleFlag(L"no-rt-cover-fade.flag"),fade_off=fade_off_asked && tools,fade=by_place && !fade_off;if(fade)renderer.cover_fade.store(true);
                    if(shadowed_asked){char shadowed_row[200]{};sprintf_s(shadowed_row,"{\"event\":\"native_rt_cover_shadowed\",\"on\":%s%s}\n",!refused && shadowed?"true":"false",
                        !tools?",\"refused\":\"not a bounded run\"":refused?",\"refused\":\"the cover off\"":!shadowed?",\"refused\":\"without an accepted rt-fill-traced\"":"");Log(shadowed_row);}
                    char cover_row[420]{};sprintf_s(cover_row,"{\"event\":\"native_rt_cover_light\",\"on\":%s,\"default\":true,\"dose\":%s,\"by_place\":%s%s%s%s%s%s%s}\n",refused?"false":"true",
                        cover_dose<1.f?(cover_dose>0.f?"0.5":"0"):"1.0",by_place?"true":"false",refused?",\"why\":\"":"",refused?refused:"",refused?"\"":"",
                        (asked_off || asked_half || asked_full) && !tools?",\"test_refused\":\"not a bounded run\"":"",asked_full && tools && !refused && cover_dose==1.f?",\"test_full\":true":"",fade?(fade_off_asked?",\"fade\":true,\"fade_test_refused\":\"not a bounded run\"":",\"fade\":true"):fade_off && by_place?",\"fade\":false,\"fade_off\":\"no-rt-cover-fade\"":
                        fade_off_asked && !tools?",\"fade\":false,\"fade_test_refused\":\"not a bounded run\"":fade_off_asked?",\"fade\":false,\"fade_test_refused\":\"the cover not by place\"":",\"fade\":false");Log(cover_row);
                    // test_full only when it holds (the D-0350 final review's L7); rt-cover-light-100.flag in a bounded run but not held (the cover refused, or a test dose beside it: 0.5, or none by no-rt-cover-light.flag) says so on its own row (its step review's L3).
                    if(asked_full && tools && (refused || cover_dose!=1.f))Log(refused && cover_dose>0.f?"{\"event\":\"native_rt_cover_light_100\",\"refused\":\"the cover refused\"}\n":"{\"event\":\"native_rt_cover_light_100\",\"refused\":\"a test dose\"}\n");}
                    // I-0144 tranche 3, D-0316's placement, a test tool since 5f (D-0324, Thomas 2026-12-01 01:28: « Oui C »: the traced sun at the authored
                    // lighting's direction, the light sets' light 0, by default, play sessions included): rt-sun-shaft.flag (a bounded run with the rays) puts the
                    // play sun at the light shafts' direction, the drawn sun's place (ApplyNativeSunShaft in 10: the pixels' light 0, the sun's shadow rays; the
                    // shafts and the fog unchanged; the sky dome's forward light block takes the override too, light 0 being moved only in the records asked under
                    // the view's map areas whose light 0 is within 2 degrees of their default sun: whether the dome's programmes read light 0's direction is not
                    // checked). no-rt-sun-shaft.flag, its earlier way back, is the default now (its row's "test_off", redundant, "off_refused" outside a
                    // bounded run); asked with rt-sun-shaft.flag it refuses it (step review 5's L3: the marks then say one thing).
                    // rt-sun-light.flag (I-0144, Thomas's option 3 asked 2026-11-30 14:11; a test tool, a bounded run with the rays alone): the sun at
                    // the lighting's direction, the drawn disc and the screen shafts turned onto it (01's rt_sun_light_on); its row's "light"; it wins over rt-sun-shaft.flag.
                    {const bool asked_off=ModuleFlag(L"no-rt-sun-shaft.flag"),off=asked_off && WitnessToolsAllowed();
                        const bool asked_light=ModuleFlag(L"rt-sun-light.flag"),light=asked_light && WitnessToolsAllowed() && rt_usable;
                        const bool asked_on=ModuleFlag(L"rt-sun-shaft.flag"),on=asked_on && WitnessToolsAllowed() && rt_usable && !light && !off;
                        rt_sun_light_on=light;rt_sun_shaft_on=on;
                        const char* const on_refused=!asked_on || on?"":!WitnessToolsAllowed()?",\"on_refused\":\"not a bounded run\"":!rt_usable?",\"on_refused\":\"no rays\"":
                            light?",\"on_refused\":\"rt-sun-light\"":",\"on_refused\":\"no-rt-sun-shaft\"";
                        char sun_row[360]{};sprintf_s(sun_row,"{\"event\":\"native_rt_sun_shaft\",\"on\":%s,\"armed\":%s,\"default\":false,\"test_on\":%s%s,\"test_off\":%s%s,\"light\":%s%s}\n",
                            on?"true":"false",on?"true":"false",on?"true":"false",on_refused,off?"true":"false",asked_off && !off?",\"off_refused\":\"not a bounded run\"":"",
                            light?"true":"false",asked_light && !light?(WitnessToolsAllowed()?",\"light_refused\":\"no rays\"":",\"light_refused\":\"not a bounded run\""):"");Log(sun_row);}
                    // I-0144 5g (01's rt_sun_turn_on): the sun's turn and elevation, a test tool for Thomas's sheets of the Peak; refused outside a bounded run,
                    // without the rays and beside rt-sun-shaft.flag or rt-sun-light.flag (their own moves of the sun).
                    bool sun_turn_files=false;   // D-0325 (its step review's L2): the turn tool's files present, honoured or not
                    {int turn=0,high=0;for(int d=5;d<360 && !turn;d+=5){wchar_t name[40]{};swprintf_s(name,L"rt-sun-turn-%d.flag",d);if(ModuleFlag(name))turn=d;}
                        for(int d=10;d<=80 && !high;d+=10){wchar_t name[40]{};swprintf_s(name,L"rt-sun-high-%d.flag",d);if(ModuleFlag(name))high=d;}
                        sun_turn_files=turn || high;
                        if(turn || high){const char* refused=!WitnessToolsAllowed()?"not a bounded run":!rt_usable?"no rays":ModuleFlag(L"rt-sun-shaft.flag")?"rt-sun-shaft":ModuleFlag(L"rt-sun-light.flag")?"rt-sun-light":nullptr;   // the files, honoured or not (its step review's L1)
                            rt_sun_turn_on=!refused;if(rt_sun_turn_on){rt_sun_turn_deg=static_cast<float>(turn);rt_sun_high_deg=static_cast<float>(high);}
                            char turn_row[200]{};sprintf_s(turn_row,"{\"event\":\"native_rt_sun_turn\",\"on\":%s,\"turn\":%d,\"high\":%d,\"turn_step\":5%s%s%s}\n",rt_sun_turn_on?"true":"false",turn,high,
                                refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(turn_row);}}
                    // I-0144 5g (D-0325, 01's rt_sun_zones_on): the zones' sun settings, by default with the rays; no-rt-sun-zones.flag (a bounded run) the
                    // way back; off beside the other moves of the sun (rt-sun-shaft, rt-sun-light, the turn tool), which its row names.
                    {const bool asked_off=ModuleFlag(L"no-rt-sun-zones.flag"),off=asked_off && WitnessToolsAllowed();
                        // In a bounded run the other moves' files set the zones aside whether or not they were honoured (its step review's L2).
                        const bool files=WitnessToolsAllowed() && (sun_turn_files || ModuleFlag(L"rt-sun-shaft.flag") || ModuleFlag(L"rt-sun-light.flag"));
                        rt_sun_zones_on=rt_usable && !off && !files && !rt_sun_shaft_on && !rt_sun_light_on && !rt_sun_turn_on;
                        const char* const why=rt_sun_zones_on?"":!rt_usable?",\"why\":\"no rays\"":off?",\"why\":\"no-rt-sun-zones\"":rt_sun_turn_on || sun_turn_files?",\"why\":\"rt-sun-turn\"":
                            rt_sun_light_on?",\"why\":\"rt-sun-light\"":",\"why\":\"rt-sun-shaft\"";
                        char zones_row[240]{};sprintf_s(zones_row,"{\"event\":\"native_rt_sun_zones\",\"on\":%s,\"default\":true,\"zones\":%zu,\"test_off\":%s%s%s}\n",rt_sun_zones_on?"true":"false",
                            std::size(kNativeSunZones),off?"true":"false",asked_off && !off?",\"off_refused\":\"not a bounded run\"":"",why);Log(zones_row);}
                    // D-0328 (01's rt_sun_disc_yaw_only): rt-sun-disc-yaw-only.flag, a bounded run's test tool, keeps a `yaw` sky's disc at its own elevation (the azimuth alone).
                    if(ModuleFlag(L"rt-sun-disc-yaw-only.flag")){rt_sun_disc_yaw_only=WitnessToolsAllowed();
                        Log(rt_sun_disc_yaw_only?"{\"event\":\"native_rt_sun_disc_yaw_only\",\"on\":true}\n":"{\"event\":\"native_rt_sun_disc_yaw_only\",\"on\":false,\"refused\":\"not a bounded run\"}\n");}
                    (void)NativeGradingLutBlend();   // I-0144 12.1 suite 10 (D-0344's step review, L2): the retired grading-lut-blend.flag's refusal row at startup, whatever frames follow
                    // I-0144 5d (the step review's L4): the YEBIS screen shafts' state, so a run proves them off (no-yebis-shafts.flag, or no-yebis.flag for every pass).
                    // "on" conjoins what is known at startup of 13b_prepare_model_frame.inc's gates: the tone-map pass (13b:1463, frame->tonemap, 13b:1549), the glare family (13b:1548, NativeYebisPass(L"glare")),
                    // the shafts pass, the Graphics setting (13b:1586, shafts_flag) and the bloom's strength (13b:1495: 0 weighs the glare, so the shafts riding it, by 0), the two settings as they stand at startup.
                    // NOT known at startup: the per-area LightShaft Enable (the slot's globals), which 13b's native_yebis_shafts rows say per plan ("refused":"disabled"); the settings changed later in a menu
                    // (the native_settings rows); the runtime refusals of the glare (its luminance, its plan's and shape's refusals: 13b:1627-1628's « glare skipped », AppendNativeShafts' own) and of the tone map
                    // (a frame without frame->tonemap), which 13b's rows name too (step review 3's L1 and L2).
                    {const bool yebis_setting=NativeSettingsCurrent().shafts;   // the Graphics light-shafts row, read by the native_settings row above
                     const int yebis_bloom=int(NativeSettingsCurrent().bloom);   // percent of DS3's own (13b:1495)
                     const bool yebis_on=NativeYebisPass(L"shafts") && NativeYebisPass(L"glare") && NativeYebisPass(L"tonemap") && yebis_setting && yebis_bloom>0;
                     char yebis_row[352]{};sprintf_s(yebis_row,"{\"event\":\"native_yebis_shafts_state\",\"on\":%s,\"setting\":%s,\"bloom\":%d,\"glare\":%s,\"tonemap\":%s%s%s}\n",yebis_on?"true":"false",yebis_setting?"true":"false",yebis_bloom,NativeYebisPass(L"glare")?"true":"false",NativeYebisPass(L"tonemap")?"true":"false",ModuleFlag(L"no-yebis-shafts.flag")?",\"test_off\":\"no-yebis-shafts.flag\"":"",ModuleFlag(L"no-yebis.flag")?",\"all_off\":\"no-yebis.flag\"":"");Log(yebis_row);}
                    // The sun's casters (01's NativeSunAllCasters, D-0316's default; the step review's H1: the collect's row is written only once the
                    // variant has been on, so a run with rt-sun-masked.flag proves it here): all casters by default, the original's with the test tool;
                    // the start's state, written before any frame and so before any share variant: `all` and `masked` for the views that are not a
                    // cutscene's, `cutscene` for those that are (the scene's whole test, 05's cutscene, false under D-0364's option; D-0330, NativeSunAllCastersAt(true): "original", "none" with no traced
                    // sun); the live state, a share variant's included, is native_sun_all_casters' `on`, `raw_cutscene_view`, `raw_remo_playing` and `free` (the test's halves as read and D-0364's option; the rule reads the gated whole test, 05's cutscene, since I-0144 RESULT-36) and `sun_off_in_effect` (12's CollectNativeRtScene; `view_sun_off` there the view's own answer).
                    // `sun_off_masked` (I-0144 12.1 suite 12, 01's NativeSunOffMasked): the rule in effect, so false under rt-sun-masked.flag (every view
                    // the original's casters already); `sun_off_refused` where the flag stands outside a bounded run; `builtin`
                    // (01's NativeSunBuiltIn, the default since RESULT-15; D-0349: out of the integrator's frames, 07),
                    // `builtin_test_off` under no-rt-sun-builtin.flag there (its way back; outside a bounded run that file is refused, the list above).
                    {const bool asked_masked=ModuleFlag(L"rt-sun-masked.flag");char casters_row[384]{};   // sun_off_masked: 01's NativeSunOffMasked, builtin: 01's NativeSunBuiltIn (I-0144 12.1 suite 12)
                        sprintf_s(casters_row,"{\"event\":\"native_sun_casters\",\"all\":%s,\"masked\":%s%s,\"redundant_flag\":%s,\"cutscene\":\"%s\",\"sun_off_masked\":%s%s,\"builtin\":%s%s}\n",rt_usable && NativeSunAllCasters()?"true":"false",rt_usable && !NativeSunAllCasters()?"true":"false",   // no traced sun: neither (the second review's L5)
                            
                            asked_masked && WitnessToolsAllowed()==false?",\"masked_refused\":\"not a bounded run\"":"",ModuleFlag(L"rt-sun-all-casters.flag")?"true":"false",!rt_usable?"none":NativeSunAllCastersAt(true)?"all":"original",rt_usable && NativeSunOffMasked() && NativeSunAllCasters()?"true":"false",
                            !ModuleFlag(L"rt-sun-off-masked.flag")?"":WitnessToolsAllowed()==false?",\"sun_off_refused\":\"not a bounded run\"":"",rt_usable && NativeSunBuiltIn()?"true":"false",
                            WitnessToolsAllowed() && ModuleFlag(L"no-rt-sun-builtin.flag")?",\"builtin_test_off\":\"no-rt-sun-builtin.flag\"":"");Log(casters_row);}
                    // I-0125 R6d: the water's texels coloured by what their ray met, a diagnostic (journaled: R6d's final review).
                    // I-0144 tranche 2 step 4 (a diagnostic, off by default; a bounded run alone, the water's witness too, WitnessToolsAllowed): it also
                    // colours the GI's diffuse rays' misses (one class a channel) and the probes' (journaled: native_rt_sky_witness_probes).
                    if(ModuleFlag(L"rt-sky-witness.flag")){
                        if(rt_usable && WitnessToolsAllowed()){renderer.rt_sky_witness=true;Log("{\"event\":\"native_rt_sky_witness\",\"on\":true}\n");}
                        else Log("{\"event\":\"native_rt_sky_witness\",\"on\":false,\"refused\":\"not a bounded run, or no rays\"}\n");}
                    // I-0122 R4a: the unshadowed local lights shaded natively from one world-space list, on with the rays (their batches
                    // without the rays' scene).
                    if(rt_usable){renderer.rt_lights=true;Log("{\"event\":\"native_rt_lights\",\"on\":true}\n");}
                    // I-0125 R6b: the deferred surfaces' specular ambient traced in place of the region cubes' draws (I-0131 R10a: the
                    // cubes' raster pass and no-rt-reflect.flag are removed; a frame the rays do not serve has no specular ambient).
                    if(rt_usable){renderer.rt_reflect=true;Log("{\"event\":\"native_rt_reflect\",\"on\":true}\n");}
                    // I-0129 R9a: the traced probes (the forward rows' ambient on the GI frames, their sun's mask with the traced sun);
                    // no-rt-probes.flag keeps DS3's baked probes (a test tool).
                    if(rt_usable && !ModuleFlag(L"no-rt-probes.flag")){renderer.rt_probes=true;effect_probe::on=true;Log("{\"event\":\"native_rt_probes\",\"on\":true}\n");}
                    // I-0125 R6c: the water's g_ReflectionTexture traced (R6f, D-0251: the mirror view removed; no-water-reflection.flag:
                    // the black default).
                    if(rt_usable && NativeReflectionEnabled()){renderer.rt_water=true;Log("{\"event\":\"native_rt_water\",\"on\":true}\n");}
                    // I-0126 R7a: the deferred surfaces' diffuse ambient traced, denoised by RR or, R7c, NRD (whenever the rays are usable: R7c,
                    // D-0251, removed the no-rt-gi.flag comparison and the SSAO).
                    // I-0148 H2 (test tools, a bounded run alone, on NRD's frames): REBLUR's settings that may lose the GI's energy, each off or eased
                    // apart (rt_denoise.h); journalled outside the rays' block, a refusal too (the fifth step review's M1, L2).
                    for(const auto& [nrd_name,nrd_bit]:{std::pair{"rt-nrd-no-firefly",kRtDenoiseNoFirefly},std::pair{"rt-nrd-no-fast-clamp",kRtDenoiseNoFastClamp},std::pair{"rt-nrd-no-prepass",kRtDenoiseNoPrepass},
                        std::pair{"rt-nrd-no-stabilize",kRtDenoiseNoStabilize},std::pair{"rt-nrd-firefly-3",kRtDenoiseFirefly3},std::pair{"rt-nrd-hitdist-weight-max",kRtDenoiseHitWeightMax},
                        std::pair{"rt-nrd-no-blur",kRtDenoiseNoBlur},std::pair{"rt-nrd-blur-8",kRtDenoiseBlur8}}){
                        wchar_t nrd_file[40]{};swprintf_s(nrd_file,L"%hs.flag",nrd_name);if(!ModuleFlag(nrd_file))continue;
                        // The step review's L1: rt-nrd-blur-8 beside rt-nrd-no-blur (which wins in rt_denoise.cpp) refused, so no row claims it.
                        const bool nrd_beside=nrd_bit==kRtDenoiseBlur8 && ModuleFlag(L"rt-nrd-no-blur.flag");
                        const bool nrd_on=rt_usable && WitnessToolsAllowed() && !nrd_beside;if(nrd_on)rt_denoise_test_bits.fetch_or(nrd_bit,std::memory_order_relaxed);
                        char nrd_row[192]{};sprintf_s(nrd_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s.flag\",\"on\":%s%s}\n",nrd_name,nrd_on?"true":"false",
                            nrd_on?",\"frames\":\"nrd\"":!WitnessToolsAllowed()?",\"refused\":\"not a bounded run\"":!rt_usable?",\"refused\":\"no rays\"":",\"refused\":\"rt-nrd-no-blur\"");Log(nrd_row);}   // the run's refusal first, then the rays', then rt-nrd-no-blur's
                    // I-0148 (the second step review's M1): the GI's test tools journalled when the rays are not usable too. « not a bounded run » first, as their own rows (the step review's L2 of 537f08f73).
                    if(!rt_usable){if(ModuleFlag(L"rt-probe-inside.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_probe_inside\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_probe_inside\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-probe-inside-cycle.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-nrd-flat-near-cycle.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-gi-off-cycle.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-gi-mean-out.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_gi_mean_out\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_gi_mean_out\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-lights-exact.flag") || ModuleFlag(L"rt-lights-split.flag") || ModuleFlag(L"rt-lights-coin.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_lights_variant\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_lights_variant\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-lights-pt-nrd.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_lights_pt_nrd\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_lights_pt_nrd\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        // I-0144 RESULT-18 (its step review's L3): the TAA-as-RR and the spheres' scale tools refused without rays too
                        if(ModuleFlag(L"rt-local-taa-rr.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_local_taa_rr\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_local_taa_rr\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                        if(ModuleFlag(L"rt-light-sphere-half.flag") || ModuleFlag(L"rt-light-sphere-quarter.flag") || ModuleFlag(L"rt-light-sphere-15.flag") || ModuleFlag(L"rt-light-sphere-10.flag") || ModuleFlag(L"rt-light-sphere-full.flag"))Log(WitnessToolsAllowed()?"{\"event\":\"native_rt_light_sphere_scale\",\"on\":false,\"refused\":\"no rays\"}\n":"{\"event\":\"native_rt_light_sphere_scale\",\"on\":false,\"refused\":\"not a bounded run\"}\n");}
                    if(rt_usable){renderer.rt_gi=true;
                        // R7a's diagnostics: the GI's hits without their ambient (the cache's, since I-0132 R11d) or the local lights.
                        renderer.rt_gi_diagnostic=(ModuleFlag(L"rt-gi-no-ambient.flag")?kRtReflectGiNoAmbient:0u)|(ModuleFlag(L"rt-gi-no-local.flag")?kRtReflectGiNoLocal:0u)|
                            (ModuleFlag(L"rt-gi-no-sky.flag")?kRtReflectGiNoSky:0u)|(ModuleFlag(L"rt-gi-skip-alpha.flag")?kRtReflectGiSkipAlpha:0u)|(ModuleFlag(L"rt-cache-witness.flag")?kRtReflectCacheWitness:0u)|   // R7b: the misses' share
                            (ModuleFlag(L"rt-gi-no-glossy.flag")?kRtReflectGiNoGlossy:0u);   // I-0126 R7d's diagnostic
                        // I-0144 5e's hit witness (rt-hit-witness.flag, a diagnostic): with the sky witness taken (a bounded run), the probes' hits by class.
                        if(ModuleFlag(L"rt-hit-witness.flag")){if(renderer.rt_sky_witness.load(std::memory_order_relaxed)){renderer.rt_gi_diagnostic|=kRtReflectHitWitness;Log("{\"event\":\"native_rt_hit_witness\",\"on\":true}\n");}
                            else Log("{\"event\":\"native_rt_hit_witness\",\"on\":false,\"refused\":\"no sky witness\"}\n");}
                        if(renderer.rt_gi_diagnostic&kRtReflectGiSkipAlpha)Log("{\"event\":\"native_rt_gi_skip_alpha\",\"on\":true}\n");   // I-0144 5e's test tool, journalled
                        // I-0144 5f (its step review L3): the sky's rule (01's kNativeSkyExtent), on unless rt-sky-casts.flag (a bounded run's test tool) takes it off; read both ways by the runner.
                        Log(NativeSkyCasts()?"{\"event\":\"native_rt_sky_casts\",\"on\":true}\n":!ModuleFlag(L"rt-sky-casts.flag")?"{\"event\":\"native_rt_sky_casts\",\"on\":false}\n":"{\"event\":\"native_rt_sky_casts\",\"on\":false,\"refused\":\"not a bounded run\"}\n");   // the final review's L2: the flag present but refused
                        // I-0148 H3 (rt-probe-inside.flag, a test tool of a bounded run, off by default until its sheet): the probes' pass takes its
                        // variant pipeline (rt_reflect_probe_inside); the row says whether the probes' pass runs to read it (no-rt-probes.flag).
                        if(ModuleFlag(L"rt-probe-inside.flag")){const bool inside=WitnessToolsAllowed() && renderer.rt_probes && !ModuleFlag(L"no-rt-cache.flag");if(inside)renderer.rt_gi_diagnostic|=kRtReflectProbeInside;
                            Log(inside?"{\"event\":\"native_rt_probe_inside\",\"on\":true,\"pipeline\":\"rt_reflect_probe_inside\"}\n":!WitnessToolsAllowed()?"{\"event\":\"native_rt_probe_inside\",\"on\":false,\"refused\":\"not a bounded run\"}\n":!renderer.rt_probes?"{\"event\":\"native_rt_probe_inside\",\"on\":false,\"refused\":\"no-rt-probes\"}\n":"{\"event\":\"native_rt_probe_inside\",\"on\":false,\"refused\":\"no-rt-cache\"}\n");}
                        // I-0148 « Next » 1 (rt-probe-inside-cycle.flag, 04 FollowRtProbeInsideCycle): the variant on every other world picture's
                        // frames, under the same conditions; refused beside rt-probe-inside.flag (the variant all the run) and world-burst.flag.
                        if(ModuleFlag(L"rt-probe-inside-cycle.flag")){const bool beside=ModuleFlag(L"rt-probe-inside.flag"),no_cache=ModuleFlag(L"no-rt-cache.flag");
                            const bool pictures=WitnessPictures(true);   // the step review's L1: the cycle follows the world pictures
                            const bool burst=ModuleFlag(L"world-burst.flag");   // the fourth step review's L1: a burst's pictures could straddle a switch
                            const bool cycle=WitnessToolsAllowed() && pictures && !burst && renderer.rt_probes && !no_cache && !beside;rt_probe_inside_cycle.store(cycle,std::memory_order_relaxed);
                            Log(cycle?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":true,\"pipeline\":\"rt_reflect_probe_inside\",\"sides\":\"the variant after odd world pictures\"}\n":
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                !pictures?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"no world pictures\"}\n":
                                burst?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"world-burst\"}\n":
                                !renderer.rt_probes?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"no-rt-probes\"}\n":
                                no_cache?"{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"no-rt-cache\"}\n":
                                "{\"event\":\"native_rt_probe_inside\",\"cycle\":true,\"on\":false,\"refused\":\"rt-probe-inside\"}\n");}
                        // I-0148 « Next » 2 (rt-nrd-flat-near-cycle.flag, 04 FollowRtNrdFlatNearCycle): NRD's signal variant on every other world
                        // picture's frames (NRD's frames alone: no effect where RR or the PT level runs); refused beside world-burst.flag (the fourth step
                        // review's L1: the burst's 32 pictures, one every frame, can follow a marked picture within the frames the switch takes).
                        if(ModuleFlag(L"rt-nrd-flat-near-cycle.flag")){const bool pictures=WitnessPictures(true),burst=ModuleFlag(L"world-burst.flag"),cycle=WitnessToolsAllowed() && pictures && !burst;rt_nrd_flat_near_cycle.store(cycle,std::memory_order_relaxed);
                            Log(cycle?"{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":true,\"pipeline\":\"rt_reflect_nrd_signal_near\",\"frames\":\"nrd\",\"sides\":\"the variant after odd world pictures\"}\n":
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                !pictures?"{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":false,\"refused\":\"no world pictures\"}\n":
                                "{\"event\":\"native_rt_nrd_flat_near\",\"cycle\":true,\"on\":false,\"refused\":\"world-burst\"}\n");}
                        // I-0148 « Next » 2, S15 (rt-gi-off-cycle.flag, 04 FollowRtGiOffCycle): the traced GI's composite off on the world pictures 2 and 3 of every four (A B B A), kept on the others, under the
                        // same conditions; refused beside world-burst.flag and beside rt-baked-ambient.flag (which already takes the GI off for the whole run; renderer.baked_ambient is set above, at its flag).
                        if(ModuleFlag(L"rt-gi-off-cycle.flag")){const bool pictures=WitnessPictures(true),burst=ModuleFlag(L"world-burst.flag"),baked=renderer.baked_ambient.load(std::memory_order_relaxed) || ModuleFlag(L"rt-baked-ambient.flag");
                            const bool cycle=WitnessToolsAllowed() && pictures && !burst && !baked;rt_gi_off_cycle.store(cycle,std::memory_order_relaxed);
                            Log(cycle?"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":true,\"sides\":\"ABBA: the GI's composite off for pictures 2,3 mod 4\"}\n":
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                !pictures?"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"no world pictures\"}\n":
                                burst?"{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"world-burst\"}\n":
                                "{\"event\":\"native_rt_gi_off_cycle\",\"cycle\":true,\"on\":false,\"refused\":\"rt-baked-ambient\"}\n");}
                        // I-0148 H1 (rt-lights-exact.flag, rt-lights-split.flag, rt-lights-coin.flag: test tools of a bounded run, one at a
                        // time): RR's frames' `pt` drawn with its reference (every light its ray), its lever (the four strongest their rays) or
                        // its positive control (the estimate doubled or dropped on a coin, « Next » 3); the frames in native_rt_lights_variant's periodic row (12_scene_collect).
                        if(const bool exact=ModuleFlag(L"rt-lights-exact.flag"),split=ModuleFlag(L"rt-lights-split.flag"),coin=ModuleFlag(L"rt-lights-coin.flag");
                            exact || split || coin){
                            const bool on=WitnessToolsAllowed() && int(exact)+int(split)+int(coin)==1;
                            if(on)renderer.rt_lights_pt_variant.store(exact?1u:split?2u:3u,std::memory_order_relaxed);
                            Log(on?(exact?"{\"event\":\"native_rt_lights_variant\",\"on\":true,\"variant\":\"exact\",\"pipeline\":\"rt_lights_pt_exact\",\"frames\":\"rr\"}\n":
                                    split?"{\"event\":\"native_rt_lights_variant\",\"on\":true,\"variant\":\"split\",\"pipeline\":\"rt_lights_pt_split\",\"frames\":\"rr\"}\n":
                                    "{\"event\":\"native_rt_lights_variant\",\"on\":true,\"variant\":\"coin\",\"pipeline\":\"rt_lights_pt_coin\",\"frames\":\"rr\"}\n"):
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_lights_variant\",\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                "{\"event\":\"native_rt_lights_variant\",\"on\":false,\"refused\":\"more than one flag\"}\n");}
                        // I-0144 RESULT-18 (rt-local-taa-sphere.flag, a bounded run's test tool): the lights' spheres on the frames RR does not denoise under
                        // D-0318's rule (scene_pass.h); refused outside a bounded run.
                        if(ModuleFlag(L"rt-local-taa-sphere.flag")){const bool on=WitnessToolsAllowed();renderer.rt_local_taa_sphere.store(on,std::memory_order_relaxed);
                            char sphere_row[192]{};if(on)sprintf_s(sphere_row,"{\"event\":\"native_rt_local_taa_sphere\",\"on\":true,\"on_frames\":\"not rr\",\"lights\":\"the picked unshadowed\",\"share\":%g}\n",double(kRtLightRadiusShare));
                            Log(on?sphere_row:"{\"event\":\"native_rt_local_taa_sphere\",\"on\":false,\"refused\":\"not a bounded run\"}\n");}
                        // I-0148 « Next » 2 (rt-lights-pt-nrd.flag, a bounded run's test tool; scene_pass.h): `pt` in `shade`'s place on the frames RR does not
                        // denoise; refused outside a bounded run, beside rt-local-taa-sphere.flag (the same frames' `shade`) or a `pt` variant's flag (RR's frames' tools),
                        // and journalled with the rays unusable (the !rt_usable block above).
                        if(ModuleFlag(L"rt-lights-pt-nrd.flag")){const bool alone=!ModuleFlag(L"rt-local-taa-sphere.flag") && !ModuleFlag(L"rt-local-taa-rr.flag") && !ModuleFlag(L"rt-lights-exact.flag") && !ModuleFlag(L"rt-lights-split.flag") && !ModuleFlag(L"rt-lights-coin.flag");   // the files, accepted or not (the step review's L2)
                            const bool on=WitnessToolsAllowed() && alone;renderer.rt_lights_pt_nrd.store(on,std::memory_order_relaxed);
                            Log(on?"{\"event\":\"native_rt_lights_pt_nrd\",\"on\":true,\"on_frames\":\"not rr\",\"programme\":\"pt\"}\n":
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_lights_pt_nrd\",\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                "{\"event\":\"native_rt_lights_pt_nrd\",\"on\":false,\"refused\":\"another local lights tool\"}\n");}
                        // I-0144 RESULT-18 (rt-local-taa-rr.flag, a bounded run's test tool; Thomas 2026-12-12, « TAA comme DLSS/DLAA c'est pareil »): RR's frames' spheres on
                        // the frames RR does not denoise under D-0318's rule (scene_pass.h); refused outside a bounded run, beside rt-local-taa-sphere.flag or rt-lights-pt-nrd.flag
                        // (the same frames' other tools; the files, accepted or not).
                        if(ModuleFlag(L"rt-local-taa-rr.flag")){const bool alone=!ModuleFlag(L"rt-local-taa-sphere.flag") && !ModuleFlag(L"rt-lights-pt-nrd.flag");
                            const bool on=WitnessToolsAllowed() && alone;renderer.rt_local_taa_rr.store(on,std::memory_order_relaxed);
                            Log(on?"{\"event\":\"native_rt_local_taa_rr\",\"on\":true,\"on_frames\":\"not rr\",\"spheres\":\"rr's\"}\n":
                                !WitnessToolsAllowed()?"{\"event\":\"native_rt_local_taa_rr\",\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                "{\"event\":\"native_rt_local_taa_rr\",\"on\":false,\"refused\":\"another local lights tool\"}\n");}
                        // I-0144 RESULT-18 (rt-light-sphere-half.flag, rt-light-sphere-quarter.flag, bounded runs' test tools; scene_pass.h): the local lights' spheres
                        // scaled by 0.5 or 0.25; RESULT-20 (Thomas 2026-12-12 08:41, an intermediate radius that keeps the character's silhouette): rt-light-sphere-15.flag 0.15 and
                        // rt-light-sphere-10.flag 0.1; D-0356 (0.15 the default since): rt-light-sphere-full.flag 1, the way back. Refused outside a bounded run, two or more
                        // together, or beside rt-local-taa-sphere.flag (its share the shader's literal); without a flag that set the scale (none, or each refused), the default's row.
                        {const bool half=ModuleFlag(L"rt-light-sphere-half.flag"),quarter=ModuleFlag(L"rt-light-sphere-quarter.flag"),p15=ModuleFlag(L"rt-light-sphere-15.flag"),p10=ModuleFlag(L"rt-light-sphere-10.flag"),full=ModuleFlag(L"rt-light-sphere-full.flag");
                            const int asked=int(half)+int(quarter)+int(p15)+int(p10)+int(full);bool set=false;
                            if(asked){const bool on=WitnessToolsAllowed() && asked==1 && !ModuleFlag(L"rt-local-taa-sphere.flag");const float scale=full?1.f:half?0.5f:quarter?0.25f:p15?0.15f:0.1f;
                                if(on){renderer.rt_light_sphere_scale.store(scale,std::memory_order_relaxed);set=true;}
                                char scale_row[192]{};if(on)sprintf_s(scale_row,"{\"event\":\"native_rt_light_sphere_scale\",\"on\":true,\"scale\":%g,\"share\":%g}\n",double(scale),double(kRtLightRadiusShare*scale));
                                Log(on?scale_row:!WitnessToolsAllowed()?"{\"event\":\"native_rt_light_sphere_scale\",\"on\":false,\"refused\":\"not a bounded run\"}\n":
                                    asked>1?"{\"event\":\"native_rt_light_sphere_scale\",\"on\":false,\"refused\":\"several flags\"}\n":
                                    "{\"event\":\"native_rt_light_sphere_scale\",\"on\":false,\"refused\":\"beside rt-local-taa-sphere\"}\n");}
                            // D-0356 (its step review's L3, L4): the scale in force whenever no flag set it (none given, or refused), and on which frames it is drawn.
                            if(!set){char default_row[320]{};sprintf_s(default_row,"{\"event\":\"native_rt_light_sphere_default\",\"scale\":%g,\"share\":%g,\"frames\":\"the rt level's rr frames and the pt level's integrator (I-0144 RESULT-23), and the frames rt-local-taa-rr or rt-lights-pt-nrd draws with them\"}\n",double(renderer.rt_light_sphere_scale.load()),double(kRtLightRadiusShare*renderer.rt_light_sphere_scale.load()));Log(default_row);}}
                        renderer.rt_gi_mean=ModuleFlag(L"rt-gi-mean.flag");   // I-0126 R7d: the GI's bias check (R7-PLAN §8), beside the world pictures
                        renderer.rt_gi_mean_out=renderer.rt_gi_mean.load() && WitnessToolsAllowed() && ModuleFlag(L"rt-gi-mean-out.flag");   // I-0148 H2: NRD's output in the check's place
                        if(ModuleFlag(L"rt-gi-mean-out.flag"))Log(renderer.rt_gi_mean_out.load()?"{\"event\":\"native_rt_gi_mean_out\",\"on\":true,\"frames\":\"nrd\"}\n":   // the step review's M1: journalled, its refusal too
                            !WitnessToolsAllowed()?"{\"event\":\"native_rt_gi_mean_out\",\"on\":false,\"refused\":\"not a bounded run\"}\n":"{\"event\":\"native_rt_gi_mean_out\",\"on\":false,\"refused\":\"no rt-gi-mean\"}\n");
                        // I-0126 R7b: the radiance cache at the hits (no-rt-cache.flag, a diagnostic: the hits get no ambient at all; I-0132 R11d, D-0262: R7a's baked ambient removed).
                        const bool cache=!ModuleFlag(L"no-rt-cache.flag");renderer.rt_cache=cache;
                        char gi_row[160]{};sprintf_s(gi_row,"{\"event\":\"native_rt_gi\",\"on\":true,\"cache\":%s}\n",cache?"true":"false");Log(gi_row);}
                    // I-0122 R4c: the PT level's direct light (the settings' level pt or rt-pt.flag), on the frames RR denoises.
                    // I-0128 R8b: its paths' vertices (the settings' bounces) and the bias check's reference (rt-pt-no-cache.flag, a diagnostic).
                    // I-0149 T1's step review L2 (the re-review's L-1: the variants too, with their flags): refused without rays, journalled.
                    // I-0149 T2: the variants' flags in one place (rt-path-half.flag, H1's positive control; rt-path-stencil-all.flag, the paired capture's).
                    // Since T2's sheet (the coordinator's choice, 2026-12-05) one path a pixel and option b, the local lights' direct light as DS3's, are
                    // the integrator's own (kRtPathSingle and kRtPathDs3Specular set by default); rt-path-two.flag (two paths a pixel) and
                    // rt-path-physical-specular.flag (the GGX lobe on the local lights, option a) the test tools taking them off; rt-path-single.flag and
                    // rt-path-ds3-specular.flag, still accepted by the runner, now ask for the default.
                    const auto path_flags_asked=[]{return (ModuleFlag(L"rt-path-one-colour.flag")?uint32_t(kRtPathOneColour):0u)|(ModuleFlag(L"rt-path-ds3-lobes.flag")?uint32_t(kRtPathDs3Lobes):0u)|
                        (ModuleFlag(L"rt-path-single.flag")?uint32_t(kRtPathSingle):0u)|(ModuleFlag(L"rt-path-half.flag")?uint32_t(kRtPathHalf):0u)|(ModuleFlag(L"rt-path-stencil-all.flag")?uint32_t(kRtPathStencilAll):0u)|
                        (ModuleFlag(L"rt-path-ds3-specular.flag")?uint32_t(kRtPathDs3Specular):0u)|(ModuleFlag(L"rt-path-two.flag")?uint32_t(kRtPathTwo):0u)|
                        (ModuleFlag(L"rt-path-physical-specular.flag")?uint32_t(kRtPathPhysicalSpecular):0u)|
                        (ModuleFlag(L"rt-path-no-dielectric.flag")?uint32_t(kRtPathNoDielectric):0u)|   // I-0149 T4: the dielectrics' screen reads left to DS3's (the way back)
                        (ModuleFlag(L"rt-path-water-half.flag")?uint32_t(kRtPathWaterHalf):0u)|   // I-0149 T4: H6's positive control (path_water's texels kept with probability ½, weighted 2)
                        // I-0149 T6: translucency's way back (GB1.y read as 0), its back-light unshadowed, its lobe Lambertian (test tools)
                        (ModuleFlag(L"rt-path-no-translucency.flag")?uint32_t(kRtPathNoTranslucency):0u)|(ModuleFlag(L"rt-path-translucency-open.flag")?uint32_t(kRtPathTranslucencyOpen):0u)|
                        (ModuleFlag(L"rt-path-translucency-diffuse.flag")?uint32_t(kRtPathTranslucencyDiffuse):0u)|
                        // I-0149 T8a: a window's light (DESIGN-T8 §4) and its two other filters (test tools until Thomas's sheet)
                        (ModuleFlag(L"rt-path-glass-light.flag")?uint32_t(kRtPathGlassLight):0u)|(ModuleFlag(L"rt-path-glass-hue.flag")?uint32_t(kRtPathGlassHue):0u)|
                        (ModuleFlag(L"rt-path-glass-saturated.flag")?uint32_t(kRtPathGlassSaturated):0u)|(ModuleFlag(L"rt-path-glass-witness.flag")?uint32_t(kRtPathGlassWitness):0u)|
                        (ModuleFlag(L"rt-path-caustics-levels.flag")?uint32_t(kRtPathCausticsLevels):0u);};   // « Next » 7's diagnostic (with the witness)
                    // The shader's bits from the asked ones: the defaults unless their test tool takes them off; the two startup-only bits dropped.
                    const auto path_flags_of=[](uint32_t asked){return (asked&~uint32_t(kRtPathTwo|kRtPathPhysicalSpecular))|((asked&kRtPathTwo)?0u:uint32_t(kRtPathSingle))|
                        ((asked&kRtPathPhysicalSpecular)?0u:uint32_t(kRtPathDs3Specular));};
                    if(!rt_usable)Log("{\"event\":\"native_rt_effects\",\"on\":false,\"off\":\"no rays\"}\n");   // I-0149 T5: on by default (D-0341), a row without rays too (T5b's final review, L1)
                    // The cards' test tools outside a bounded run: refused, a row for each file present, with rays or without (T5b's final
                    // review L1, its step review's M3); the witness with no-rt-effects.flag: refused too.
                    {const bool bounded=WitnessToolsAllowed(),no=ModuleFlag(L"no-rt-effects.flag"),witness=ModuleFlag(L"rt-effects-witness.flag");
                        const auto refuse=[](const char* flag,const char* why){
                            Log((std::string("{\"event\":\"native_test_flag\",\"flag\":\"")+flag+"\",\"on\":false,\"refused\":\""+why+"\"}\n").c_str());};
                        if(!bounded && no)refuse("no-rt-effects.flag","not a bounded run");
                        if(!bounded && witness)refuse("rt-effects-witness.flag","not a bounded run");
                        if(bounded && no && witness)refuse("rt-effects-witness.flag","with no-rt-effects.flag");}
                    if(!rt_usable && (ModuleFlag(L"rt-path.flag") || path_flags_asked())){
                        const uint32_t asked=path_flags_asked();
                        char path_row[160]{};sprintf_s(path_row,"{\"event\":\"native_rt_path\",\"on\":false,\"asked\":%u,\"flags\":%u,\"refused\":\"%s\"}\n",asked,path_flags_of(asked),
                            !WitnessToolsAllowed()?"not a bounded run":"no rays");Log(path_row);}   // « not a bounded run » first (the step review's L2 of 537f08f73)
                    // I-0149 T7a's final review L3: the medium's and path_ser's test flags (answered inside the rays' block below) refused here when rays are unusable,
                    // « not a bounded run » first as their own rows (the step review's L1, L2); each sites flag present a row named as theirs (rt-ser-sites.flag, its N).
                    if(!rt_usable){const char* no_rays_reason=!WitnessToolsAllowed()?"not a bounded run":"no rays";
                        for(const wchar_t* test_flag:{L"rt-path-water-hidden.flag",L"rt-path-water-surface-hidden.flag",L"rt-path-water-no-tint.flag",L"rt-path-water-fresnel-z0.flag",L"rt-path-water-slope-1.flag",L"rt-path-water-slope-03.flag",L"rt-path-water-alpha-10.flag",L"rt-path-water-glint-off.flag",L"rt-path-water-cost-cycle.flag",L"rt-path-water-turbid-10.flag",L"rt-path-water-inscatter.flag",L"rt-path-water-inscatter-low.flag",L"rt-path-water-inscatter-high.flag",L"rt-path-water-miss-witness.flag",L"rt-path-depth-witness.flag",L"rt-path-caustics-photons-4.flag",L"rt-path-medium.flag",L"rt-path-medium-witness.flag",L"rt-path-medium-ref.flag",L"rt-path-medium-eye.flag",L"rt-path-medium-ref-sun.flag",L"rt-path-medium-out.flag",L"rt-path-medium-legs.flag",L"rt-path-medium-water.flag",L"rt-path-medium-water-witness.flag",L"rt-ser-no-reorder.flag",L"rt-path-water-no-ser.flag",L"rt-path-probe.flag"})if(ModuleFlag(test_flag)){
                            char test_row[200]{};sprintf_s(test_row,"{\"event\":\"native_test_flag\",\"flag\":\"%ls\",\"on\":false,\"refused\":\"%s\"}\n",test_flag,no_rays_reason);Log(test_row);}
                        // the clear water's file (it asks for the default, D-0359): refused for the rays alone (the step review's L1 of 988a5bce4)
                        if(ModuleFlag(L"rt-path-water-clear.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-clear.flag\",\"on\":false,\"refused\":\"no rays\",\"test_default\":true}\n");
                        // the caustics' file (it asks for the default since T8b step 4, D-0359): the same
                        if(ModuleFlag(L"rt-path-caustics.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-path-caustics.flag\",\"on\":false,\"refused\":\"no rays\",\"test_default\":true}\n");
                        // I-0149 T8t (its step review's L1): the new water at the RT level (D-0369, by default), its way back's file refused for the rays alone (its native_rt_water_level row, as with rays)
                        if(ModuleFlag(L"no-rt-water-surface.flag"))Log("{\"event\":\"native_rt_water_level\",\"on\":false,\"default\":true,\"off\":\"no rays\"}\n");
                        for(int n=0;n<32;++n){wchar_t name[32]{};swprintf_s(name,L"rt-ser-sites-%d.flag",n);if(ModuleFlag(name)){char sites_row[200]{};
                            sprintf_s(sites_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-ser-sites.flag\",\"on\":false,\"sites\":%d,\"refused\":\"%s\"}\n",n,no_rays_reason);Log(sites_row);}}}
                    if(rt_usable){const bool pt=NativeRtPtRequested();renderer.rt_pt=pt;const uint32_t bounces=NativeRtBouncesRequested();renderer.rt_bounces=bounces;
                        const bool reference=ModuleFlag(L"rt-pt-no-cache.flag");renderer.rt_path_reference=reference;
                        const bool grid=!ModuleFlag(L"no-rt-light-grid.flag");renderer.rt_light_grid=grid;   // I-0128 R8c: the hits' light grid
                        const bool roulette=!ModuleFlag(L"no-rt-roulette.flag");renderer.rt_roulette=roulette;   // I-0132 R11a: Russian roulette past the first vertex (the default)
                        renderer.rt_ser=!ModuleFlag(L"no-rt-ser.flag");   // I-0132 R11b: shader execution reordering on the PT level's paths (the default)
                        // I-0149 (path_ser's hang, RESULT-08-T7): rt-ser-no-reorder.flag, a test tool: path_ser's library without MaybeReorderThread (rt_scene.h); its row
                        // A bounded run's tool (T7a's final review L2); its row after rt-path's decision below, rt-path's state beside (path_ser is made only with it).
                        const bool no_reorder_asked=ModuleFlag(L"rt-ser-no-reorder.flag");if(no_reorder_asked && WitnessToolsAllowed())ds3native::rt_path_ser_no_reorder.store(true);
                        // I-0149 T8u (RESULT-16's final review L2): rt-path-water-no-ser.flag, a bounded run's test tool: path_water_ser refused (the water's pixel shader), path_ser kept (rt_scene.h); its row below
                        const bool water_no_ser_asked=ModuleFlag(L"rt-path-water-no-ser.flag");
                        // I-0149 T1 (workstream 12.3, lane B; DESIGN §4), the PT level's path integrator (rt_path.hlsli) in the place of the sun's pass,
                        // `pt`, the GI and trace_hit: by default since D-0349 (Thomas 2026-12-09, « Pour l'instant bascule »), armed whenever the rays
                        // run, play sessions included; the level is live (R12f), so the renderer draws it on the PT level's frames RR denoises
                        // (RtPathFrame) and draws every other PT frame as the RT level's, the chain it replaced no longer running at the PT level.
                        // Its frames take the cover's fills traced and shadowed (EncodeNativeLighting, the collect's forward rows: what
                        // rt-fill-traced.flag with rt-cover-shadowed.flag gave its test runs), the RT level's frames D-0328's raster fills.
                        // rt-path.flag, its test tool until then, now asks for the default (its row's "test_default"). Its variants (kRtPath*,
                        // a bounded run's test tools, refused outside one, the default then): rt-path-one-colour.flag (the specular at the
                        // light's colour alone, decision (c)), rt-path-ds3-lobes.flag (DS3's terms, the positive control), rt-path-two.flag (two
                        // paths a pixel, one a lobe), rt-path-half.flag, rt-path-stencil-all.flag and rt-path-physical-specular.flag (T2's tools);
                        // rt-path-no-dielectric.flag (T4: the water's refraction, the glass's and the crystals' reads left to DS3's), rt-path-water-half.flag
                        // (T4: H6's positive control); rt-path-no-translucency.flag, rt-path-translucency-open.flag and rt-path-translucency-diffuse.flag
                        // (T6); rt-path-glass-light.flag with rt-path-glass-hue.flag, rt-path-glass-saturated.flag or rt-path-glass-witness.flag (T8a). A combination its checks refuse, or rt-ao.flag (D-0308's test tool), leaves the integrator off for the run: its PT
                        // frames are then the RT level's (no way back to the replaced chain).
                        {const bool bounded=WitnessToolsAllowed();const uint32_t present=path_flags_asked(),asked=bounded?present:0u;
                            // I-0149 T8b step 4 (D-0359, Thomas 2026-12-13: « on garde les caustiques, de la magie peut éclairer l'eau »): the water's caustics
                            // (kRtPathCaustics, the sun's photons refracted by the water onto what lies under it, rt_path.hlsli's path_caustics and CausticFactor)
                            // on by default whenever the integrator runs, play sessions included, SER on or off (every integrator build takes them, path_ser's
                            // libraries included); no-rt-path-caustics.flag their way back (accepted in play); rt-path-caustics.flag, their test tool before the
                            // default, now asks for the default (its row's "test_default"). Off beside rt-path-ds3-lobes (the control's sun is DS3's), not a refusal.
                            const char* caustics_off=ModuleFlag(L"no-rt-path-caustics.flag")?"no-rt-path-caustics.flag":(asked&kRtPathDs3Lobes)?"with rt-path-ds3-lobes (the control's sun is DS3's)":nullptr;
                            const char* refused=(asked&kRtPathHalf) && !(asked&kRtPathTwo)?"rt-path-half without rt-path-two (the half control is the two paths' diffuse one: T2's step review L2)":
                                (asked&kRtPathTwo) && (asked&kRtPathSingle)?"rt-path-two with rt-path-single":
                                (asked&kRtPathWaterHalf) && (asked&kRtPathNoDielectric)?"rt-path-water-half with rt-path-no-dielectric (no water layer to perturb)":
                                (asked&(kRtPathTranslucencyOpen|kRtPathTranslucencyDiffuse)) && (asked&kRtPathNoTranslucency)?"rt-path-translucency-open or -diffuse with rt-path-no-translucency (no translucency to change)":
                                // T6's step review L2: the control's own terms ignore the two tools, and t read as 0 would take it off today's chain
                                (asked&(kRtPathTranslucencyOpen|kRtPathTranslucencyDiffuse|kRtPathNoTranslucency)) && (asked&kRtPathDs3Lobes)?"a translucency tool with rt-path-ds3-lobes (the control keeps DS3's translucency)":
                                // T8a: a filter without the glass's light, the two filters at once, the control (its local light's share one channel)
                                (asked&(kRtPathGlassHue|kRtPathGlassSaturated)) && !(asked&kRtPathGlassLight)?"rt-path-glass-hue or -saturated without rt-path-glass-light":
                                (asked&kRtPathGlassHue) && (asked&kRtPathGlassSaturated)?"rt-path-glass-hue with rt-path-glass-saturated":
                                (asked&kRtPathGlassWitness) && (!(asked&kRtPathGlassLight) || (asked&(kRtPathGlassHue|kRtPathGlassSaturated)))?"rt-path-glass-witness without rt-path-glass-light or with a filter (the control's red alone)":
                                (asked&kRtPathGlassLight) && (asked&kRtPathNoDielectric)?"rt-path-glass-light with rt-path-no-dielectric (no record flagged a pane: T8a's step review M4)":
                                (asked&kRtPathGlassLight) && (asked&kRtPathDs3Lobes)?"rt-path-glass-light with rt-path-ds3-lobes (the control keeps DS3's untinted shadows)":
                                // the final review's M2: T8a is compiled in the arms' builds alone (path_trace's and path_glass's, rt_scene.h), path_ser's libraries without it
                                (asked&kRtPathGlassLight) && renderer.rt_ser.load()?"rt-path-glass-light with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":
                                // « Next » 7's diagnostic: the witness's colours by level, so with the caustics on and their witness (T8b step 4: the caustics a default, below)
                                (asked&kRtPathCausticsLevels) && (caustics_off || !ModuleFlag(L"rt-path-caustics-witness.flag"))?"rt-path-caustics-levels without the caustics on and rt-path-caustics-witness":
                                (asked&kRtPathPhysicalSpecular) && (asked&(kRtPathDs3Specular|kRtPathDs3Lobes))?"rt-path-physical-specular with rt-path-ds3-specular or rt-path-ds3-lobes (option b's step review L3)":
                                (asked&kRtPathOneColour) && !(asked&kRtPathPhysicalSpecular)?"rt-path-one-colour without rt-path-physical-specular (decision (c) on the GGX lobe; option b takes DS3's specular colour)":
                                // D-0349's step review L6: the cover's test tools the integrator's fills would contradict (a bounded run's)
                                renderer.fill_witness.load() || renderer.baked_ambient.load() || (renderer.rt_fill_traced.load() && renderer.cover_fills.load()!=0.f)?"with a cover test tool (rt-fill-witness, rt-baked-ambient, or rt-fill-traced without an accepted rt-cover-shadowed)":
                                renderer.rt_ao_test.load()?"with rt-ao.flag (its occlusion term at the PT level would miss the integrator's light: the re-review's L-6, D-0308)":nullptr;
                            // The journal: `asked` the bits the files ask (the startup-only ones included; 0 outside a bounded run, their files
                            // then refused as test tools), `flags` the shader's (the defaults in, the startup-only ones out; option b's second step review L2).
                            const uint32_t flags=path_flags_of(asked)|(refused || caustics_off?0u:uint32_t(kRtPathCaustics));
                            if(!refused){renderer.rt_path_flags=flags;renderer.rt_path=true;if(flags&kRtPathGlassLight)ds3native::rt_path_medium_arms.store(true);   // T8a: kinds 16 and 22 from the arms' builds
                                // T8b's positive control, a bounded run's with the caustics on (no integrator bit: the grid's ceiling negative)
                                if(bounded && (flags&kRtPathCaustics) && ModuleFlag(L"rt-path-caustics-witness.flag"))ds3native::rt_path_caustics_witness.store(true);
                                // T8b « Next » 7: the maps' history beside the world pictures (SceneRenderer::RecordCausticDump), a bounded run's with the caustics
                                if(bounded && (flags&kRtPathCaustics) && ModuleFlag(L"rt-path-caustics-dump.flag"))ds3native::rt_path_caustics_dump.store(true);
                                // T8r's final review M1: path_water_ser's texels and the pixel shader's on the world pictures' frames through SER (SceneRenderer's rt_path_water_identity_*), a bounded run's
                                // (not beside rt-path-water-cost-cycle.flag: its second draw falls in the water's GPU zone, the identity's second step review's L2)
                                if(bounded && ModuleFlag(L"rt-path-water-identity.flag") && !ModuleFlag(L"rt-path-water-cost-cycle.flag"))ds3native::rt_path_water_identity.store(true);
                                // T8b: the local family's elevation cut lowered (rt-path-caustics-local-low.flag, a bounded run's with the caustics on; rt_path.hlsli's CausticLocalLow)
                                if(bounded && (flags&kRtPathCaustics) && ModuleFlag(L"rt-path-caustics-local-low.flag"))ds3native::rt_path_caustics_local_low.store(true);
                                // T8b « Next » 7's diagnostic: the water (WatDpt's rows and the surface's) not drawn on the integrator's frames, the bed seen as the paths light it
                                if(bounded && ModuleFlag(L"rt-path-water-hidden.flag"))ds3native::rt_path_water_hidden.store(true);}
                            char path_row[400]{};sprintf_s(path_row,"{\"event\":\"native_rt_path\",\"on\":%s,\"default\":true,\"pt_level\":%s,\"asked\":%u,\"flags\":%u%s%s%s%s%s}\n",refused?"false":"true",pt?"true":"false",asked,flags,
                                refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"",!bounded && present?",\"test_refused\":\"not a bounded run\"":"",ModuleFlag(L"rt-path.flag")?",\"test_default\":true":"");Log(path_row);
                            // T8b step 4: the caustics' default row (D-0359; "off" why not; their frames in the periodic native_rt_path_caustics rows)
                            {const char* why=refused?"the integrator off":caustics_off;char caustics_row[256]{};
                                sprintf_s(caustics_row,"{\"event\":\"native_rt_path_caustics_default\",\"on\":%s,\"default\":true,\"pt_level\":%s%s%s%s%s}\n",why?"false":"true",pt?"true":"false",
                                    why?",\"off\":\"":"",why?why:"",why?"\"":"",ModuleFlag(L"rt-path-caustics.flag")?",\"test_default\":true":"");Log(caustics_row);}
                            if(ModuleFlag(L"rt-path-water-hidden.flag")){char hidden_row[240]{};sprintf_s(hidden_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-hidden.flag\",\"on\":%s,\"pt_level\":%s%s}\n",
                                ds3native::rt_path_water_hidden.load()?"true":"false",pt?"true":"false",!bounded?",\"refused\":\"not a bounded run\"":refused?",\"refused\":\"the integrator off\"":"");Log(hidden_row);}
                            // I-0149 « Next » 7 (lane B's tenth thread): the water's words on the integrator's frames (rt_scene.h's rt_path_water_words): the three test tools
                            // a bounded run's (no-tint, fresnel-z0, surface-hidden), the clear water a default (D-0359, below) and, since T8s, the water's surface a default with it; each with the integrator on; none beside
                            // rt-path-water-hidden (no water drawn), the tools not beside the clear water (it holds the tint's and z's), the surface hidden not beside the surface's words. The five tools that became the surface's
                            // default parts (rt-path-water-fresnel-off, -spec-off, -no-distort, -under, -ripple) are removed (PRINCIPLES 9; their files are no longer read). Decided in
                            // this order against the words already accepted, never the files present: the clear water first, then no-tint, z0, the surface hidden, then the surface, so
                            // a refused tool never refuses the clear water or another tool (the step review's M2 of 988a5bce4).
                            // rt-path-caustics-photons-4.flag (a bounded run's, with the caustics on): four photons a texel a frame.
                            {const struct {const wchar_t* file;const char* name;uint32_t bit;bool test;} words_flags[]{
                                    {L"rt-path-water-clear.flag","rt-path-water-clear.flag",kRtWaterClear,false},{L"rt-path-water-no-tint.flag","rt-path-water-no-tint.flag",kRtWaterNoTint,true},
                                    {L"rt-path-water-fresnel-z0.flag","rt-path-water-fresnel-z0.flag",kRtWaterFresnelZ0,true},{L"rt-path-water-surface-hidden.flag","rt-path-water-surface-hidden.flag",kRtWaterSurfaceHidden,true}};
                                uint32_t words{};
                                // I-0149 « Next » 7, the clear water by default at the PT (D-0359, Thomas's word after the sheets of slots k2 and l1): kRtWaterClear on
                                // whenever the integrator runs, no file needed; no-rt-path-water-clear.flag its way back (accepted in play, DS3's tinted water
                                // then); rt-path-water-clear.flag, its file before the default, now asks for the default (its row's "test_default"). Refused, the
                                // default as the file: the integrator off, rt-path-water-hidden, rt-path-no-dielectric. Of the three test tools, no-tint and fresnel-z0 hold words the clear
                                // water sets and surface-hidden draws no surface, so these three are refused beside it (a run of theirs adds no-rt-path-water-clear.flag).
                                const bool clear_off=ModuleFlag(L"no-rt-path-water-clear.flag");
                                {const char* why=clear_off?"no-rt-path-water-clear.flag":refused?"the integrator off":ds3native::rt_path_water_hidden.load()?"with rt-path-water-hidden (no water drawn)":
                                        (flags&kRtPathNoDielectric)?"with rt-path-no-dielectric (no traced refraction to absorb)":nullptr;
                                    char clear_row[260]{};sprintf_s(clear_row,"{\"event\":\"native_rt_path_water_clear\",\"on\":%s,\"default\":true,\"pt_level\":%s%s%s%s%s}\n",why?"false":"true",pt?"true":"false",
                                        why?",\"off\":\"":"",why?why:"",why?"\"":"",ModuleFlag(L"rt-path-water-clear.flag")?",\"test_default\":true":"");Log(clear_row);
                                    if(!why)words|=kRtWaterClear;}
                                for(const auto& f:words_flags){if(!ModuleFlag(f.file))continue;
                                    const char* why=f.bit==kRtWaterClear?((words&kRtWaterClear)?nullptr:clear_off?"with no-rt-path-water-clear.flag":"the default refused (its native_rt_path_water_clear row)"):
                                        f.test && !bounded?"not a bounded run":refused?"the integrator off":ds3native::rt_path_water_hidden.load()?"with rt-path-water-hidden (no water drawn)":
                                        f.test && f.bit!=kRtWaterSurfaceHidden && (words&kRtWaterClear)?"with the clear water (the default: add no-rt-path-water-clear.flag; it holds the tint's and z's words)":
                                        f.bit==kRtWaterSurfaceHidden && (words&(kRtWaterFresnelZ0|kRtWaterClear))?"with the surface's words (no surface drawn; the clear water's: add no-rt-path-water-clear.flag)":nullptr;
                                    if(!why)words|=f.bit;
                                    char words_row[300]{};sprintf_s(words_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":%s,\"pt_level\":%s%s%s%s%s}\n",f.name,why?"false":"true",pt?"true":"false",
                                        why?",\"refused\":\"":"",why?why:"",why?"\"":"",f.bit==kRtWaterClear?",\"test_default\":true":"");Log(words_row);}
                                // « Next » 7: rt-path-water-turbid-10.flag (a bounded run's test tool, with the clear water accepted): ten times pure water's absorption;
                                // its scale stored before the words (the step review's L4 of 6a30dccd7: no frame of clear water at scale 1 between them)
                                if(ModuleFlag(L"rt-path-water-turbid-10.flag")){const char* why=!bounded?"not a bounded run":!(words&kRtWaterClear)?(clear_off?"with no-rt-path-water-clear.flag":"the clear water refused (its native_rt_path_water_clear row)"):nullptr;
                                    if(!why)ds3native::rt_path_water_absorb_scale.store(kRtWaterTurbidScale);
                                    char turbid_row[220]{};sprintf_s(turbid_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-turbid-10.flag\",\"on\":%s,\"scale\":%u%s%s%s}\n",why?"false":"true",
                                        ds3native::rt_path_water_absorb_scale.load(),why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(turbid_row);}
                                // I-0149 T8y: rt-path-water-inscatter.flag, -low.flag and -high.flag (a bounded run's test tools, with the clear water accepted and the surface on, refused with no-rt-path-water-surface.flag and, at the startup's RT level, with no-rt-water-surface.flag (path_water drawing nothing there; a live switch to the PT level does not restore the refused tool, named): the sun's single scattering in the water, rt_path.hlsli's PathWaterInscatter; s_s 0.05, 0.02, 0.15 per metre,
                                // rt_scene.h's kRtWaterInscatter*): one at a time (more than one present: every one refused, none taken, as rt-lights-exact/-split/-coin); its value stored before the words' first frame, as the turbid scale; a row each (per_mille the stored value, 0 refused)
                                {const struct {const wchar_t* file;const char* name;uint32_t value;} insc[]{{L"rt-path-water-inscatter.flag","rt-path-water-inscatter.flag",kRtWaterInscatter},
                                        {L"rt-path-water-inscatter-low.flag","rt-path-water-inscatter-low.flag",kRtWaterInscatterLow},{L"rt-path-water-inscatter-high.flag","rt-path-water-inscatter-high.flag",kRtWaterInscatterHigh}};
                                    int insc_present=0;for(const auto& f:insc)insc_present+=ModuleFlag(f.file)?1:0;
                                    for(const auto& f:insc){if(!ModuleFlag(f.file))continue;
                                        const char* why=!bounded?"not a bounded run":insc_present>1?"more than one of the rt-path-water-inscatter flags":ModuleFlag(L"no-rt-path-water-surface.flag")?"with no-rt-path-water-surface.flag":!pt && ModuleFlag(L"no-rt-water-surface.flag")?"at the RT level with no-rt-water-surface.flag (no water drawn by path_water)":!(words&kRtWaterClear)?(clear_off?"with no-rt-path-water-clear.flag":"the clear water refused (its native_rt_path_water_clear row)"):nullptr;
                                        if(!why)ds3native::rt_path_water_inscatter.store(f.value);
                                        char insc_row[300]{};sprintf_s(insc_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":%s,\"pt_level\":%s,\"per_mille\":%u%s%s%s}\n",f.name,why?"false":"true",pt?"true":"false",   // I-0149 T8y (L4): pt_level as the sibling rows carry it
                                            why?0u:ds3native::rt_path_water_inscatter.load(),why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(insc_row);}}
                                // « Next » 7's measure (rt-path-water-miss-witness.flag, a bounded run's test tool): the refracted ray meeting nothing written flat (rt_scene.h)
                                if(ModuleFlag(L"rt-path-water-miss-witness.flag")){const char* why=!bounded?"not a bounded run":refused?"the integrator off":ds3native::rt_path_water_hidden.load()?"with rt-path-water-hidden (no water drawn)":
                                        (flags&kRtPathNoDielectric)?"with rt-path-no-dielectric (no traced refraction)":nullptr;
                                    if(!why)ds3native::rt_path_water_miss_witness.store(true);
                                    char miss_row[220]{};sprintf_s(miss_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-miss-witness.flag\",\"on\":%s%s%s%s}\n",why?"false":"true",
                                        why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(miss_row);}
                                // I-0149 T8w (rt-path-depth-witness.flag, a bounded run's test tool): every pixel with a raster surface written flat in the integrator's specular output by the eye's own ray against the raster's depth (green met where the raster's surface is, red in front of it, blue not met there, yellow without records; rt_scene.h's kRtDepthWitness, rt_path.hlsli's PathDepthWitness)
                                if(ModuleFlag(L"rt-path-depth-witness.flag")){const char* why=!bounded?"not a bounded run":refused?"the integrator off":!pt?"not the PT level (no integrator frame)":
                                        renderer.rt_ser.load()?"with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":nullptr;   // the step review's L2 and L5
                                    if(!why){ds3native::rt_path_depth_witness.store(true);ds3native::rt_path_medium_arms.store(true);}   // kinds 16 and 22 from the arms' builds (rt_path.hlsli: the witness compiled there alone)
                                    char depth_row[220]{};sprintf_s(depth_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-depth-witness.flag\",\"on\":%s%s%s%s}\n",why?"false":"true",
                                        why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(depth_row);}
                                // I-0149 T8s (DESIGN-T8 « T8s », its design review): the water's surface at the PT level, on by default with the clear water (D-0363: Thomas's « Oui » to its x0.15 sheet,
                                // 2026-12-14 05:08 Paris; merged off for an hour before it, behind a flag since retired; path_water shades the surface itself: the rippled normal,
                                // the water's Fresnel, the traced refraction and reflection, the lights' glints; DS3's surface programme patched to pass C1 through, its `under` pass, the RT level's t54 draw skipped, the photons
                                // taking the same slope scale); no-rt-path-water-surface.flag its way back (accepted in play: DS3's surface programme over the clear water with its Schlick split, path_water refracting by the flat normal, s 1 for the photons, at every drawn water slice the records hold, photons-only sets included: not exactly the default before T8s, the final step review's M4; the water's one query, PathWaterHit, answers every frame);
                                // no-rt-path-water-clear.flag implies it (DS3's tinted water whole). The row says why not.
                                {const char* off=ModuleFlag(L"no-rt-path-water-surface.flag")?"no-rt-path-water-surface.flag":!(words&kRtWaterClear)?(clear_off?"with no-rt-path-water-clear.flag":"the clear water off (its native_rt_path_water_clear row)"):nullptr;
                                    char surface_row[300]{};sprintf_s(surface_row,"{\"event\":\"native_rt_path_water_surface\",\"on\":%s,\"default\":%s,\"pt_level\":%s%s%s%s}\n",off?"false":"true","true",pt?"true":"false",
                                        off?",\"off\":\"":"",off?off:"",off?"\"":"");Log(surface_row);
                                    if(!off)words|=kRtWaterSurface;}
                                // The surface's test tools (a bounded run's, with the surface on; refused with no-rt-path-water-surface.flag or whatever turned it off): rt-path-water-slope-1.flag (s 1.0, the unscaled maps),
                                // rt-path-water-slope-03.flag (s 0.3; refused with slope-1), rt-path-water-alpha-10.flag (alpha0 0.10), rt-path-water-glint-off.flag (no glints: the lights' reflection left out).
                                {bool slope_one=false;const struct {const wchar_t* file;const char* name;int kind;} surface_tools[]{
                                        {L"rt-path-water-slope-1.flag","rt-path-water-slope-1.flag",0},{L"rt-path-water-slope-03.flag","rt-path-water-slope-03.flag",1},
                                        {L"rt-path-water-alpha-10.flag","rt-path-water-alpha-10.flag",2},{L"rt-path-water-glint-off.flag","rt-path-water-glint-off.flag",3}};
                                    for(const auto& tool:surface_tools){if(!ModuleFlag(tool.file))continue;
                                        const char* why=!bounded?"not a bounded run":refused?"the integrator off":!(words&kRtWaterSurface)?"the surface is off (its native_rt_path_water_surface row)":
                                            tool.kind==1 && slope_one?"with rt-path-water-slope-1.flag":nullptr;
                                        if(!why){if(tool.kind==0){slope_one=true;ds3native::rt_path_water_slope.store(1.0f);}else if(tool.kind==1)ds3native::rt_path_water_slope.store(0.3f);
                                            else if(tool.kind==2)ds3native::rt_path_water_alpha.store(0.10f);else ds3native::rt_path_water_glint_off.store(true);}
                                        char tool_row[240]{};sprintf_s(tool_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":%s%s%s%s}\n",tool.name,why?"false":"true",
                                            why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(tool_row);}}
                                ds3native::rt_path_water_words.store(words);
                                // I-0149 T8t (the CONTRACT as amended 2026-12-14; rt_scene.h's rt_water_level): the new water at the RT level, by default (D-0369, Thomas 2026-12-15: « Oui pour l'eau »; its way back
                                // no-rt-water-surface.flag, accepted in play; rt-water-surface.flag, the option while it was off, retired): path_water drawn on the RT level's frames too, an off-screen or hidden leg lit by the RT level's one bounce. It needs the surface's word (the clear water and the
                                // surface accepted above: the integrator not refused at startup, path_water's programmes being its). Its row on every launch with rays, its default named; without rays the file's row is the no-rays list's.
                                {const char* why=ModuleFlag(L"no-rt-water-surface.flag")?"no-rt-water-surface.flag":!(words&kRtWaterSurface)?"the surface is off (its native_rt_path_water_surface row)":nullptr;   // (its second step review's M-a: the RT level's frames need no t54 mirror, its plane the PT level's default without it)
                                    if(!why)ds3native::rt_water_level.store(true);
                                    char level_row[260]{};sprintf_s(level_row,"{\"event\":\"native_rt_water_level\",\"on\":%s,\"default\":true,\"pt_level\":%s%s%s%s}\n",why?"false":"true",pt?"true":"false",
                                        why?",\"off\":\"":"",why?why:"",why?"\"":"");Log(level_row);}
                                if(ModuleFlag(L"rt-path-caustics-photons-4.flag")){const char* why=!bounded?"not a bounded run":refused || !(flags&kRtPathCaustics)?"without the caustics on":nullptr;
                                    if(!why)ds3native::rt_path_caustics_photons.store(kRtCausticPhotonsMost);
                                    char photons_row[220]{};sprintf_s(photons_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-caustics-photons-4.flag\",\"on\":%s,\"photons\":%u%s%s%s}\n",why?"false":"true",
                                        ds3native::rt_path_caustics_photons.load(),why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(photons_row);}
                                // I-0149 T8r (rt-path-water-cost-cycle.flag, a measuring run's test tool: rt_scene.h's kRtCostCycleSteps cuts, one a native_rt_gpu window, the picture wrong on purpose):
                                // with rt-gpu-measure (its windows are the cuts'), the surface and the caustics on (the cuts take parts of both away); the first window runs cut 0.
                                if(ModuleFlag(L"rt-path-water-cost-cycle.flag")){const char* why=!bounded?"not a bounded run":refused?"the integrator off":!renderer.rt_gpu_measure.load()?"without rt-gpu-measure.flag":
                                        !pt?"not at the PT level":!(words&kRtWaterSurface)?"the surface is off (its native_rt_path_water_surface row)":!(flags&kRtPathCaustics)?"without the caustics on":
                                        ModuleFlag(L"rt-path-water-glint-off.flag") || ModuleFlag(L"rt-path-water-slope-1.flag") || ModuleFlag(L"rt-path-water-slope-03.flag") || ModuleFlag(L"rt-path-water-alpha-10.flag")?"with a surface test tool":nullptr;   // the step review's L1, L4
                                    if(!why)ds3native::rt_cost_cycle.store(0);
                                    char cycle_row[240]{};sprintf_s(cycle_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-cost-cycle.flag\",\"on\":%s,\"steps\":%u%s%s%s}\n",why?"false":"true",
                                        ds3native::kRtCostCycleSteps,why?",\"refused\":\"":"",why?why:"",why?"\"":"");Log(cycle_row);}}}
                        if(no_reorder_asked){char reorder_row[224]{};sprintf_s(reorder_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-ser-no-reorder.flag\",\"on\":%s,\"rt_ser\":%s,\"rt_path\":%s%s}\n",
                            WitnessToolsAllowed()?"true":"false",renderer.rt_ser.load()?"true":"false",renderer.rt_path.load()?"true":"false",WitnessToolsAllowed()?"":",\"refused\":\"not a bounded run\"");Log(reorder_row);}
                        // Refused as its neighbours (rt-ser-sites-N, rt-path-probe): not a bounded run, SER off or without an accepted rt-path.flag (the water's SER is made only with them); and beside an accepted rt-path-water-identity.flag (its atomic, set above: it compares path_water_ser); set only when accepted.
                        if(water_no_ser_asked){const char* refused=!WitnessToolsAllowed()?"not a bounded run":
                                !renderer.rt_ser.load()?"with SER off (no-rt-ser.flag: path_water_ser is not made)":!renderer.rt_path.load()?"without an accepted rt-path.flag (path_water_ser is not made)":
                                ds3native::rt_path_water_identity.load()?"with rt-path-water-identity.flag accepted (it compares path_water_ser)":nullptr;
                            if(!refused)ds3native::rt_path_water_no_ser.store(true);
                            char water_no_ser_row[240]{};sprintf_s(water_no_ser_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-water-no-ser.flag\",\"on\":%s,\"rt_ser\":%s,\"rt_path\":%s%s%s%s}\n",refused?"false":"true",
                                renderer.rt_ser.load()?"true":"false",renderer.rt_path.load()?"true":"false",refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(water_no_ser_row);}
                        // I-0149 (path_ser's hang, the RCA's lead 4): rt-ser-sites-N.flag (N 0 to 31), a test tool: path_ser's library with the reorder at the
                        // sites N names (rt_scene.h); refused beside rt-ser-no-reorder.flag or a second N, with SER off or without an accepted rt-path.flag (path_ser
                        // is made only with it: the final review's L1 and its step review's L1); its row (N, SER's state, rt-path's).
                        {int sites=-1;bool twice=false;
                            for(int n=0;n<32;++n){wchar_t name[32]{};swprintf_s(name,L"rt-ser-sites-%d.flag",n);if(ModuleFlag(name)){twice=twice || sites>=0;sites=n;}}
                            if(sites>=0){const char* refused=!WitnessToolsAllowed()?"not a bounded run":twice?"a second rt-ser-sites flag":ds3native::rt_path_ser_no_reorder.load()?"with rt-ser-no-reorder.flag":
                                    !renderer.rt_ser.load()?"with SER off (no-rt-ser.flag: path_ser is not made)":!renderer.rt_path.load()?"without an accepted rt-path.flag (path_ser is not made)":nullptr;   // the step review's L4: a bounded run's
                                if(!refused)ds3native::rt_path_ser_sites.store(sites);
                                char sites_row[240]{};sprintf_s(sites_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-ser-sites.flag\",\"on\":%s,\"sites\":%d,\"rt_ser\":%s,\"rt_path\":%s%s%s%s}\n",refused?"false":"true",sites,
                                    renderer.rt_ser.load()?"true":"false",renderer.rt_path.load()?"true":"false",refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(sites_row);}}
                        // I-0149 (path_ser's hang, Thomas 2026-12-07): rt-path-probe.flag, a test tool: path_ser's library with its progress words (rt_scene.h), a
                        // bounded run's; refused beside the two other libraries' flags (rt-ser-no-reorder, rt-ser-sites-N), with SER off or without an accepted rt-path.flag; its row
                        if(ModuleFlag(L"rt-path-probe.flag")){const char* refused=!WitnessToolsAllowed()?"not a bounded run":ds3native::rt_path_ser_no_reorder.load()?"with rt-ser-no-reorder.flag":
                            []{for(int n=0;n<32;++n){wchar_t name[32]{};swprintf_s(name,L"rt-ser-sites-%d.flag",n);if(ModuleFlag(name))return true;}return false;}()?"with an rt-ser-sites-N.flag":   // the step review's L9: any, accepted or not
                            !renderer.rt_ser.load()?"with SER off (no-rt-ser.flag: path_ser is not made)":!renderer.rt_path.load()?"without an accepted rt-path.flag (path_ser is not made)":nullptr;
                            if(!refused)ds3native::rt_path_probe.store(true);
                            char probe_row[240]{};sprintf_s(probe_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-probe.flag\",\"on\":%s,\"rt_ser\":%s,\"rt_path\":%s%s%s%s}\n",refused?"false":"true",
                                renderer.rt_ser.load()?"true":"false",renderer.rt_path.load()?"true":"false",refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(probe_row);}
                        // I-0149 T5 (DESIGN §6.1, lane B): the effect cards, each eligible classic effect draw and E07's GPU particles (T5b) drawn again
                        // into a card atlas, their triangles in a top level of their own, read the frame after by the specular rays at both levels
                        // (SpecularSample, the water's mirror, the integrator's specular, the glass's leg): a part of the reflections. On by default at
                        // both levels, play sessions included (D-0341, Thomas 2026-12-06 « RT aussi »); no-rt-effects.flag (a bounded run's test tool)
                        // the way back; rt-effects.flag, the tool before D-0341, still accepted and changes nothing. rt-effects-witness.flag (a bounded run):
                        // the specular rays draw the cards' light alone (the leg's own dropped), a witness that they reach the rays. Their state row in
                        // 12_scene_collect.inc.
                        {const bool bounded=WitnessToolsAllowed();const bool off=bounded && ModuleFlag(L"no-rt-effects.flag");
                            renderer.rt_effects=!off;renderer.rt_effects_witness=!off && bounded && ModuleFlag(L"rt-effects-witness.flag");
                            Log(off?"{\"event\":\"native_rt_effects\",\"on\":false,\"off\":\"no-rt-effects.flag\"}\n":renderer.rt_effects_witness.load()?
                                "{\"event\":\"native_rt_effects\",\"on\":true,\"witness\":true}\n":"{\"event\":\"native_rt_effects\",\"on\":true}\n");}
                        // I-0132 R11d's test tools for the sources' sheets (D-0262): the local lights' colours, the hits' emission.
                        // Thomas's choice on R11d's sheets (2026-11-09 05:11, « Va pour x2 »): x2 until D-0293 (2026-11-16): DS3's own (x1) by default;
                        // rt-local-x2.flag and rt-local-x4.flag test tools (rt-local-x1.flag, still accepted by the runner, now does nothing).
                        // I-0144 RESULT-39 (RESULT-38's « Left », 41000000's chest): rt-local-x0.flag, a bounded run's test tool, every local light's
                        // colour 0 on the rays' list, so every pass that uploads it loses them: the native lights pass (their direct light) and
                        // the hits' (their bounce in the GI, the reflections, the radiance cache, the fog's and the probes' in-scatter, the water;
                        // the step review's M2): everything the local lights bring through the rays' list; the forward rows' light grid (the
                        // organize's words, from the lights' own params) and DS3's point lights in the effects keep them (the second review's M1).
                        // Refused with a row outside a bounded run,
                        // beside rt-local-x4 or -x2 (the step review's L2) or a physical tool (L3: its converted records keep their light).
                        {const bool x0=ModuleFlag(L"rt-local-x0.flag"),x4=ModuleFlag(L"rt-local-x4.flag"),x2=ModuleFlag(L"rt-local-x2.flag");
                            const bool physical=ModuleFlag(L"rt-local-physical-10.flag") || ModuleFlag(L"rt-local-physical-50.flag") || ModuleFlag(L"rt-local-physical-200.flag");
                            const char* refused=!x0?nullptr:!WitnessToolsAllowed()?"outside a bounded run":x4 || x2?"beside rt-local-x4 or -x2":physical?"beside a physical tool":nullptr;
                            const bool x0_on=x0 && !refused;
                            renderer.rt_local_scale=x4?4.f:x2?2.f:x0_on?0.f:1.f;   // D-0293 (Thomas, 2026-11-16, the A/B of I-0141 tranche 10): DS3's own strength for good
                            if(x0){char x0_row[160]{};sprintf_s(x0_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-local-x0.flag\",\"on\":%s%s%s%s}\n",x0_on?"true":"false",
                                refused?",\"refused\":\"":"",refused?refused:"",refused?"\"":"");Log(x0_row);}}
                        // I-0132 R11h (test tools, D-0264): the local lights in physical terms at 1/10, 1/50, 1/200 of DS3's x1 against the sun
                        // (rt-local-physical-10/-50/-200.flag); off by default: DS3's falloff with rt_local_scale (x1 since D-0293) keeps DS3's balance (Thomas,
                        // 2026-11-09 23:59, « Fais ça oui », after finding the physical sheets ugly: the fog and the daylight veil the lifted interiors).
                        renderer.rt_local_physical=ModuleFlag(L"rt-local-physical-10.flag")?0.1f:ModuleFlag(L"rt-local-physical-50.flag")?0.02f:ModuleFlag(L"rt-local-physical-200.flag")?0.005f:0.f;
                        renderer.rt_asked=true;   // the frames the rays do not serve judged (R11d, R11e; rt-fail-magenta.flag read above)
                        renderer.rt_emissive_bits=ModuleFlag(L"rt-emissive-x16.flag")?uint32_t(kRtReflectEmissiveX16):ModuleFlag(L"rt-emissive-x4.flag")?uint32_t(kRtReflectEmissiveX4):0u;
                        // I-0144 tranche 2 (a test tool, off by default): rt-sky-diffuse-x2/x4/x8.flag, the sky's radiance on the diffuse paths of the traced lighting scaled (the largest present wins).
                        {const float sky_diffuse=ModuleFlag(L"rt-sky-diffuse-x8.flag")?8.f:ModuleFlag(L"rt-sky-diffuse-x4.flag")?4.f:ModuleFlag(L"rt-sky-diffuse-x2.flag")?2.f:1.f;
                            renderer.rt_sky_diffuse=sky_diffuse;
                            if(sky_diffuse!=1.f){char sky_row[96]{};sprintf_s(sky_row,"{\"event\":\"native_rt_sky_diffuse\",\"scale\":%g}\n",double(sky_diffuse));Log(sky_row);}}
                        // I-0144 12.1 step 2 (D-0338, Thomas 2026-12-05 « Oui A »): a cutscene's frame traces its hits without the sun (scene_pass.h's
                        // rt_hit_sun_cutscene); rt-hit-sun-cutscene.flag, a bounded run's test tool read once, keeps the sun at them (I-0141's look).
                        {const bool keep=WitnessToolsAllowed() && ModuleFlag(L"rt-hit-sun-cutscene.flag");renderer.rt_hit_sun_cutscene=keep;
                            if(keep)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-hit-sun-cutscene.flag\",\"on\":true}\n");}
                        // D-0370 (Thomas 2026-12-15): D-0338 reaches RR's trace_hit by default (RtCutsceneHitBits); rt-hit-sun-cutscene-rr.flag (RESULT-38's tool) retired: a row, never read.
                        if(ModuleFlag(L"rt-hit-sun-cutscene-rr.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-hit-sun-cutscene-rr.flag\",\"on\":false,\"refused\":\"retired\"}\n");
                        // I-0144 RESULT-36 (a candidate, off by default): rt-sky-cutscene-off.flag, a bounded run's test tool read once, traces a cutscene's diffuse
                        // misses without the sky (scene_pass.h's rt_sky_cutscene_off).
                        {const bool off=WitnessToolsAllowed() && ModuleFlag(L"rt-sky-cutscene-off.flag");renderer.rt_sky_cutscene_off=off;
                            if(off)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-sky-cutscene-off.flag\",\"on\":true}\n");
                            else if(ModuleFlag(L"rt-sky-cutscene-off.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-sky-cutscene-off.flag\",\"on\":false,\"refused\":\"not a bounded run\"}\n");}
                        // D-0368 (Thomas 2026-12-15, « Oui 4eme colonne pour le mode fidélité »; I-0144 RESULT-36's sheet, RESULT-37's rule): a cutscene's frame
                        // (the faithful mode's: D-0364's option frees the cutscene test, so play's frames and the free mode's keep the sky) traces every miss
                        // without the sky at both denoisers by default (scene_pass.h's rt_sky_cutscene_all_off); rt-sky-cutscene-keep.flag, a bounded run's test
                        // tool read once, the way back. rt-sky-cutscene-all-off.flag (RESULT-37's tool, now the default) is retired: a row, never read.
                        {const bool asked=ModuleFlag(L"rt-sky-cutscene-keep.flag"),keep=asked && WitnessToolsAllowed();renderer.rt_sky_cutscene_all_off=!keep;
                            if(keep)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-sky-cutscene-keep.flag\",\"on\":true}\n");
                            else if(asked)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-sky-cutscene-keep.flag\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                            if(ModuleFlag(L"rt-sky-cutscene-all-off.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-sky-cutscene-all-off.flag\",\"on\":false,\"refused\":\"retired\"}\n");}
                        // D-0368, D-0370 (the step review's L5): one row with the faithful cutscenes' sun and sky rules as this session runs them.
                        {char rules[160]{};sprintf_s(rules,"{\"event\":\"native_rt_cutscene_rules\",\"hits_without_sun\":%s,\"trace_hit_too\":%s,\"misses_without_sky\":%s}\n",
                            renderer.rt_hit_sun_cutscene.load()?"false":"true",renderer.rt_hit_sun_cutscene.load()?"false":"true",renderer.rt_sky_cutscene_all_off.load()?"true":"false");Log(rules);}
                        // I-0144 RESULT-33 (RESULT-32's rule by default): a cutscene's frame keeps DS3's ambient rows, the models' and the effects' (scene_pass.h's
                        // rt_probe_cutscene_traced); rt-probe-cutscene-traced.flag, a bounded run's test tool read once, gives the probes' traced ambient back there.
                        // rt-probe-cutscene-ds3.flag (RESULT-32's test tool, now the default) is retired: a row, never read.
                        {const bool traced=WitnessToolsAllowed() && ModuleFlag(L"rt-probe-cutscene-traced.flag");renderer.rt_probe_cutscene_traced=traced;
                            if(traced)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-probe-cutscene-traced.flag\",\"on\":true}\n");
                            else if(ModuleFlag(L"rt-probe-cutscene-traced.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-probe-cutscene-traced.flag\",\"on\":false,\"refused\":\"not a bounded run\"}\n");
                            if(ModuleFlag(L"rt-probe-cutscene-ds3.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-probe-cutscene-ds3.flag\",\"on\":false,\"refused\":\"retired\"}\n");}
                        // I-0144 RESULT-34, D-0361 (Thomas 2026-12-14 « Oui »): D-0347's built-in sets' rule at the rays' hits too, the default (scene_pass.h's
                        // rt_hit_builtin); no-rt-hit-builtin.flag, a bounded run's way back read once; inert under no-rt-sun-builtin.flag (no built-in set then).
                        {const bool off=WitnessToolsAllowed() && ModuleFlag(L"no-rt-hit-builtin.flag");renderer.rt_hit_builtin=!off;
                            if(off)Log("{\"event\":\"native_test_flag\",\"flag\":\"no-rt-hit-builtin.flag\",\"on\":true}\n");}
                        // I-0149 T8w (RESULT-19's worms, the control of rt-path-depth-witness.flag): the rays' mesh skinned as if no slice displaced (no map bound, no new skin at each time: the collect gives the skinner no displace
                        // elements, 07_scene_lighting.inc's RtDisplaceOn); no-rt-displace.flag, a bounded run's way back read once (outside one: a row, above). Its `native_rt_skin` row's displaced counters stay 0.
                        if(!RtDisplaceOn())Log("{\"event\":\"native_test_flag\",\"flag\":\"no-rt-displace.flag\",\"on\":true}\n");
                        // I-0144 tranche 5b (D-0320, Thomas 2026-11-29): the traced volumetric fog is on by default with the rays (the light volume's means in its
                        // application), play sessions included; no-rt-fog.flag (a bounded run alone, as D-0318's no-rt-local-all.flag) gives back DS3's composite fog. Its variants are
                        // bounded-run test tools, read once: rt-fog-identity.flag (the reference light stands for the means, the rho and the bound kept: DS3's fog less its Contrast
                        // where the bound is not met), rt-fog-uniform.flag (the uniform law for the distance term), rt-fog-albedo-free.flag (the albedo bound 16 in place of 1),
                        // rt-fog-g0.flag (the phase's g 0), rt-fog-history-8.flag / -32.flag (N, 16 by default), rt-fog-rate-2.flag / -4.flag (a cell traced every second or fourth
                        // frame), rt-fog-no-cull.flag (the hidden cells traced too); rt-fog-view-1.flag to -10 (the lowest present wins): the deferred pixels' lit HDR replaced by
                        // 1 the in-scattering alone, 2 the transmittance, 3 the sun's mean x 4, 4 the ambient's mean, 5 red where the pixel's record differs from its column's,
                        // 6 the cell's count / N, 7 (5b.2) the local lights' shadow ratio (red) and its count / N (green), 9 and 10 (D-0339 F3's RCA) the column centre's Col0 and the medium's, x 0.5; rt-fog-local.flag (5b.1's local lights in the medium, fog_solve; since D-0336 on by default in play, the flag keeps them in cutscenes), rt-fog-local-unshadowed.flag (5b.2, with it: the local lights without their shadow ratio, 5b.1's term), rt-fog-fail-once.flag (5b.1: the fog's first served frame fails on purpose, the fatal close's test), rt-fog-dump.flag (5b.2's launch states: the volume's textures beside the control view's pictures, with rt-view.flag), rt-fog-density-110 / -125 / -150 / -200.flag (Thomas, 2026-11-30: the medium 1.1 to 2 times as dense, the highest present), rt-fog-noise.flag, rt-fog-noise-strong.flag (with the noise), rt-fog-ground.flag, rt-fog-self-shadow.flag, rt-fog-matter.flag (the three) and rt-fog-view-8.flag (I-0144 tranche 5m, DESIGN-MATTER: the fog's matter; the cell's density factor in primaries since 2026-11-30). rt-fog-dust.flag / rt-fog-dust-2.flag / rt-fog-dust-4.flag (I-0144 12.1, D-0339 F5: the dust of closed places, level 1 to 3). rt-fog-near.flag / rt-fog-near-2.flag / rt-fog-near-4.flag (I-0144 tranche 5d, DESIGN-SHAFTS: the near medium, n 1, 2 or 4 of the record's starting density inside DistOffset) and rt-fog-g6.flag (g 0.6) follow the density's lines below. fog-no-contrast.flag (independent of the rays, a bounded run alone) is read after this block; rt-fog.flag and rt-fog-albedo-clamp.flag retired.
                        {const auto bounded=[](const wchar_t* name){return WitnessToolsAllowed() && ModuleFlag(name);};
                            const bool fog_back=bounded(L"no-rt-fog.flag"),fog=!fog_back,fog_identity=bounded(L"rt-fog-identity.flag"),fog_uniform=bounded(L"rt-fog-uniform.flag"),
                                fog_free=bounded(L"rt-fog-albedo-free.flag"),fog_g0=bounded(L"rt-fog-g0.flag"),fog_no_cull=bounded(L"rt-fog-no-cull.flag"),fog_local_back=bounded(L"no-rt-fog-local.flag"),fog_local=fog && !fog_local_back,fog_local_cutscene=fog_local && bounded(L"rt-fog-local.flag"),fog_local_unshadowed=bounded(L"rt-fog-local-unshadowed.flag"),fog_fail_once=bounded(L"rt-fog-fail-once.flag"),fog_dump_asked=bounded(L"rt-fog-dump.flag"),fog_dump=fog_dump_asked && renderer.rt_view.load();   // the dump writes beside the control view's pictures: none without rt-view.flag (refused, a row below)
                            // I-0144 12.1 step 3 (D-0335, D-0336): the local lights in the medium by default in play (a cutscene's view keeps M2 alone; rt-fog-local.flag, a bounded run's
                            // test tool, keeps them there too; no-rt-fog-local.flag the way back), at the dose 2^-kRtFogLocalPlayDose; rt-fog-local-100, -50, -25, -12.flag
                            // (test tools, the smallest present wins) 1, 1/2, 1/4, 1/8; refused with the local lights off.
                            const uint32_t local_dose_asked=bounded(L"rt-fog-local-12.flag")?3u:bounded(L"rt-fog-local-25.flag")?2u:bounded(L"rt-fog-local-50.flag")?1u:bounded(L"rt-fog-local-100.flag")?0u:UINT32_MAX;
                            const uint32_t fog_local_dose=fog_local?(local_dose_asked!=UINT32_MAX?local_dose_asked:kRtFogLocalPlayDose):0u;
                            // The final review's L5: each dose file the smallest one beat, a row.
                            if(local_dose_asked!=UINT32_MAX)for(uint32_t dose=0;dose<local_dose_asked;++dose){static const char* const names[]={"rt-fog-local-100.flag","rt-fog-local-50.flag","rt-fog-local-25.flag"};
                                wchar_t wide[40]{};swprintf_s(wide,L"%S",names[dose]);if(!bounded(wide))continue;
                                char beaten_row[224]{};sprintf_s(beaten_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",names[dose],
                                    fog_local?"a smaller dose's flag (the smallest present wins)":!fog?"no-rt-fog.flag (the dose is the traced fog's)":"no-rt-fog-local.flag (the dose is the local lights')");Log(beaten_row);}
                            if(local_dose_asked!=UINT32_MAX && !fog_local){char dose_row[224]{};sprintf_s(dose_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",
                                local_dose_asked==3?"rt-fog-local-12.flag":local_dose_asked==2?"rt-fog-local-25.flag":local_dose_asked==1?"rt-fog-local-50.flag":"rt-fog-local-100.flag",!fog?"no-rt-fog.flag (the dose is the traced fog's)":"no-rt-fog-local.flag (the dose is the local lights')");Log(dose_row);}
                            // The sixth step review's M1: rt-fog-local.flag and rt-fog-local-unshadowed.flag refused where the local lights are off.
                            for(const bool unshadowed:{false,true}){const char* const name=unshadowed?"rt-fog-local-unshadowed.flag":"rt-fog-local.flag";
                                if(fog_local || !bounded(unshadowed?L"rt-fog-local-unshadowed.flag":L"rt-fog-local.flag"))continue;
                                char local_row[224]{};sprintf_s(local_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",name,
                                    !fog?"no-rt-fog.flag (the local lights are the traced fog's)":"no-rt-fog-local.flag (the local lights off)");Log(local_row);}
                            if(fog_local_back && !fog){char back_row[200]{};sprintf_s(back_row,"{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-local.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (the local lights are off with the traced fog)\"}\n");Log(back_row);}
                            const uint32_t fog_history=bounded(L"rt-fog-history-8.flag")?8u:bounded(L"rt-fog-history-32.flag")?32u:kRtFogHistory;
                            const uint32_t fog_rate=bounded(L"rt-fog-rate-4.flag")?4u:bounded(L"rt-fog-rate-2.flag")?2u:1u;
                            // Thomas, 2026-11-30: the medium's density by small factors (the highest present wins), DS3's own amounts by default.
                            // Without the traced fog (no-rt-fog) none: the rays' forward fog would thicken alone (the final review's L1), refused with a row.
                            const float fog_density_asked=bounded(L"rt-fog-density-200.flag")?2.f:bounded(L"rt-fog-density-150.flag")?1.5f:bounded(L"rt-fog-density-125.flag")?1.25f:bounded(L"rt-fog-density-110.flag")?1.1f:1.f;
                            const float fog_density=fog?fog_density_asked:1.f;
                            // I-0144 tranche 5m (DESIGN-MATTER): the matter's levers, none by default; rt-fog-matter is the three, rt-fog-noise-strong implies the noise; refused, with a row, without the traced fog.
                            const bool matter_asked=bounded(L"rt-fog-matter.flag"),noise_strong_asked=bounded(L"rt-fog-noise-strong.flag"),noise_asked=matter_asked || noise_strong_asked || bounded(L"rt-fog-noise.flag"),
                                ground_asked=matter_asked || bounded(L"rt-fog-ground.flag"),self_shadow_asked=matter_asked || bounded(L"rt-fog-self-shadow.flag");
                            const bool fog_noise=fog && noise_asked,fog_noise_strong=fog && noise_strong_asked,fog_ground=fog && ground_asked,fog_self_shadow=fog && self_shadow_asked;
                            if(!fog)for(const char* flag:{"rt-fog-matter","rt-fog-noise-strong","rt-fog-noise","rt-fog-ground","rt-fog-self-shadow"}){wchar_t wide[48]{};swprintf_s(wide,L"%S.flag",flag);   // the files present, each named (as the density's refusal)
                                if(bounded(wide)){char refusal_row[224]{};sprintf_s(refusal_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (the matter is the traced fog's)\"}\n",flag);Log(refusal_row);}}
                            // I-0144 12.1, D-0339 F5 (Thomas 2026-12-05 18:30): the dust of closed places, none by default; rt-fog-dust.flag level 1, rt-fog-dust-2.flag level 2, rt-fog-dust-4.flag level 3 (the extinction x 1, 2, 4; the highest present wins); refused, with a row, without the traced fog.
                            const uint32_t dust_asked=bounded(L"rt-fog-dust-4.flag")?3u:bounded(L"rt-fog-dust-2.flag")?2u:bounded(L"rt-fog-dust.flag")?1u:0u,fog_dust=fog?dust_asked:0u;
                            // D-0339 F6 (Thomas 2026-12-05 18:33): the dust's motes, rt-fog-motes.flag, off by default; refused, with a row, without the traced fog.
                            // rt-fog-motes-4.flag, rt-fog-motes-16.flag: the motes with their gain x 4, x 16; rt-fog-motes-fine.flag: x 64, the motes in moving clouds (rt_fog.h's RtFogMoteCluster), each its own brightness, twinkle and swirl, kept to beams and flames (test tools; fine > 16 > 4).
                            const uint32_t mote_gain=bounded(L"rt-fog-motes-fine.flag")?3u:bounded(L"rt-fog-motes-16.flag")?2u:bounded(L"rt-fog-motes-4.flag")?1u:0u;
                            const bool motes_asked=bounded(L"rt-fog-motes.flag") || mote_gain!=0,fog_motes=fog && motes_asked;
                            // D-0339 F6: rt-fog-motes-strict.flag, the fine arm's beam gate at 12..48 (kRtFogMoteStrict); refused, with a row, without the fine arm (rt-fog-motes-fine.flag and the traced fog).
                            const bool strict_asked=bounded(L"rt-fog-motes-strict.flag"),fog_mote_strict=fog_motes && mote_gain==3u && strict_asked;
                            if(strict_asked && !fog_mote_strict)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-motes-strict.flag\",\"on\":false,\"refused\":\"no fine arm (rt-fog-motes-fine.flag with the traced fog)\"}\n");
                            // D-0339 (Thomas 2026-12-06 02:24): rt-fog-covered.flag, the dust and the fine motes only under a cover (kRtFogCovered; the motes by a cone of four tilted rays, then the roof rule, 12.1 suite 11); refused, with a row, without the dust or the fine arm (the bold arms never test it).
                            const bool covered_asked=bounded(L"rt-fog-covered.flag"),fog_covered=covered_asked && (fog_dust!=0 || (fog_motes && mote_gain==3u));
                            if(covered_asked && !fog_covered)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-covered.flag\",\"on\":false,\"refused\":\"no dust and no fine arm (with the traced fog)\"}\n");
                            // D-0339 F3, a default on Thomas's word (2026-12-06 11:04, decisions/LOG.md D-0339): the mist at kRtFogMistDefault wherever the traced fog is; rt-fog-mist.flag 1, rt-fog-mist-2.flag 2 (x kRtFogMistStrongK; the higher wins)
                            // pick a level (rt-fog-mist.flag level 1 everywhere, the by-place levels off), no-rt-fog-mist.flag the way back (bounded runs' test tools); none under rt-fog-identity.flag (a bounded test arm,
                            // its reference without the default's mist); a level flag that does not apply is refused, with a row (the lower level beaten by the higher too), the way back under no-rt-fog.flag or the identity.
                            // D-0339 F3 v3 (bounded runs' test flags; level 3 a default only in its places, rt_fog.h's kRtFogMistPlaces): rt-fog-mist-3.flag (3) the mist's matter, the fog banks (kRtFogMistMatter), rt-fog-mist-4.flag (4) its bold arm (kRtFogMistBold).
                            // The mist by place (Thomas 2026-12-06 14:55, decisions/LOG.md D-0339): at the default (no level flag asked), a listed place's level (rt_fog.h's kRtFogMistPlaces: the Road 3; none at the Peak, m37, m45, the High Wall and Lothric Castle: D-0348, D-0350, D-0352); a level flag holds everywhere.
                            static constexpr const wchar_t* kMistFlags[4]={L"rt-fog-mist.flag",L"rt-fog-mist-2.flag",L"rt-fog-mist-3.flag",L"rt-fog-mist-4.flag"};
                            static constexpr const char* kMistNames[4]={"rt-fog-mist.flag","rt-fog-mist-2.flag","rt-fog-mist-3.flag","rt-fog-mist-4.flag"};
                            const bool mist_back=bounded(L"no-rt-fog-mist.flag");uint32_t mist_asked=0u;
                            for(uint32_t level=4u;level>=1u && !mist_asked;--level)if(bounded(kMistFlags[level-1u]))mist_asked=level;
                            const uint32_t fog_mist=fog && !fog_identity && !mist_back?(mist_asked?mist_asked:kRtFogMistDefault):0u;
                            const bool mist_fade_asked=bounded(L"rt-fog-mist-fade.flag"),mist_fade=fog_mist && !mist_asked && mist_fade_asked;   // 12.1 suite 8's final review H1/M3: the place level's fade a test tool until seen in play (a walked border), taken only with the mist by place
                            const char* const mist_off=!fog?"no-rt-fog.flag (the mist is the traced fog's)":fog_identity?"rt-fog-identity.flag (a test arm without the mist)":"no-rt-fog-mist.flag (the mist off)";
                            if(mist_asked && !fog_mist){char mist_row[220]{};sprintf_s(mist_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",kMistNames[mist_asked-1u],mist_off);Log(mist_row);}
                            for(uint32_t level=1u;level<mist_asked;++level)if(bounded(kMistFlags[level-1u])){char low_row[220]{};   // every lower level asked beside the higher: a row
                                sprintf_s(low_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",kMistNames[level-1u],fog_mist?"a higher rt-fog-mist level (the higher wins)":mist_off);Log(low_row);}
                            if(mist_back && (!fog || fog_identity))Log(!fog?"{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-mist.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (the mist is off with the traced fog)\"}\n":
                                "{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-mist.flag\",\"on\":false,\"refused\":\"rt-fog-identity.flag (a test arm without the mist)\"}\n");
                            // D-0339 F7, a default on Thomas's word (2026-12-06 05:53, decisions/LOG.md D-0339): DS3's Contrast in the traced fog (kRtFogContrast) wherever the traced fog is,
                            // a cutscene's frame included (Thomas 2026-12-06 12:02, « Oui »: RtFogDustMode);
                            // no-rt-fog-contrast.flag the way back (a bounded run's test tool).
                            const bool contrast_back=bounded(L"no-rt-fog-contrast.flag"),fog_contrast=fog && !contrast_back;
                            // D-0339 F2: rt-fog-far-light.flag, the lit colour rho x J held to the luminance of rho x ref past 40 m (kRtFogFarLight); refused, with a row, without the traced fog or with its identity.
                            const bool far_light_asked=bounded(L"rt-fog-far-light.flag"),fog_far_light=fog && !fog_identity && far_light_asked;
                            if(far_light_asked && !fog_far_light)Log(fog?"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-far-light.flag\",\"on\":false,\"refused\":\"rt-fog-identity.flag (its reference stands for the light)\"}\n":"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-far-light.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (the far light is the traced fog's)\"}\n");
                            if(motes_asked && !fog){char motes_row[224]{};sprintf_s(motes_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"no-rt-fog.flag (the motes are the traced fog's)\"}\n",mote_gain==3?"rt-fog-motes-fine.flag":mote_gain==2?"rt-fog-motes-16.flag":mote_gain==1?"rt-fog-motes-4.flag":"rt-fog-motes.flag");Log(motes_row);}   // the winning file named (the step review's L1)
                            if(dust_asked && !fog){char dust_row[224]{};sprintf_s(dust_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"no-rt-fog.flag (the dust is the traced fog's)\"}\n",dust_asked==3?"rt-fog-dust-4.flag":dust_asked==2?"rt-fog-dust-2.flag":"rt-fog-dust.flag");Log(dust_row);}
                            if(fog_density_asked!=fog_density){char density_row[192]{};sprintf_s(density_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-density-%d.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (the density is the traced fog's)\"}\n",int(fog_density_asked*100.f+0.5f));Log(density_row);}   // the winning file named (the step review's L3)
                            // I-0144 tranche 5d (DESIGN-SHAFTS §1, §2): the near medium's factor n (rt-fog-near.flag 1, rt-fog-near-2.flag 2, rt-fog-near-4.flag 4, the higher present wins, 0 none; fog_medium.w), refused with a row under no-rt-fog,
                            // the uniform law (it has no sphere), the identity (it reproduces DS3's amounts) or a matter lever (the two are not combined); rt-fog-g6.flag (g 0.6, fog_slices.w), refused with rt-fog-g0.flag (g 0 wins) and under no-rt-fog.flag (g is the traced fog's: not latched there, step review 3's L5).
                            const bool near4_asked=bounded(L"rt-fog-near-4.flag"),near2_asked=bounded(L"rt-fog-near-2.flag"),near_asked=near4_asked || near2_asked || bounded(L"rt-fog-near.flag");   // Thomas asked for x2 too: 4 > 2 > 1
                            const char* near_refusal=!fog?"no-rt-fog.flag (the near medium is the traced fog's)":fog_uniform?"rt-fog-uniform.flag (the uniform law has no sphere)":fog_identity?"rt-fog-identity.flag (the identity reproduces DS3's amounts)":(noise_asked || ground_asked || self_shadow_asked)?"a matter lever (the near medium and the matter are not combined)":nullptr;
                            const float fog_near=near_asked && !near_refusal?(near4_asked?kRtFogNear4:near2_asked?kRtFogNear2:kRtFogNear1):0.f;
                            if(near_asked && near_refusal){char near_row[288]{};sprintf_s(near_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",near4_asked?"rt-fog-near-4.flag":near2_asked?"rt-fog-near-2.flag":"rt-fog-near.flag",near_refusal);Log(near_row);}
                            const bool g6_asked=bounded(L"rt-fog-g6.flag"),fog_g6=fog && g6_asked && !fog_g0;
                            if(g6_asked && !fog)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-g6.flag\",\"on\":false,\"refused\":\"no-rt-fog.flag (g is the traced fog's)\"}\n");
                            else if(g6_asked && fog_g0)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-g6.flag\",\"on\":false,\"refused\":\"rt-fog-g0.flag (g 0 wins)\"}\n");
                            // I-0144 12.1 step 3 (STUDY-MEDIUM's M2; D-0333, D-0335: the default since the Peak bridge confirmed it in play, Thomas 2026-12-04): the place's own reference
                            // light (kRtFogPlace, fog_place), with the albedo bound kRtFogAlbedoFree, in play and in cutscenes. no-rt-fog-place.flag (a bounded run's test tool) gives back
                            // D-0320's open-sky reference and bound 1; off under no-rt-fog (it is the traced fog's) and with the identity (its reference stands for the means).
                            const bool place_back=bounded(L"no-rt-fog-place.flag");
                            const bool fog_place=fog && !fog_identity && !place_back;
                            // The final review's L5, L6: the place's flags that cannot apply, a row each; rt-fog-place.flag retired (M2 the default), refused wherever it lies.
                            if(place_back && (!fog || fog_identity)){char place_row[224]{};sprintf_s(place_row,"{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-place.flag\",\"on\":false,\"refused\":\"%s\"}\n",
                                !fog?"no-rt-fog.flag (the place's reference is the traced fog's)":"rt-fog-identity.flag (its reference stands for the means)");Log(place_row);}
                            if(fog_free && fog_place)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-albedo-free.flag\",\"on\":false,\"refused\":\"the place's reference (D-0335: its albedo bound is already 16)\"}\n");
                            // I-0144 12.1 (the level-only arm): rt-fog-place-level.flag (a bounded run's test tool) makes the place's reference set the level alone (kRtFogPlaceLevel); refused, a row, without the place's reference.
                            const bool place_level_asked=bounded(L"rt-fog-place-level.flag"),fog_place_level=fog_place && place_level_asked;
                            if(place_level_asked && !fog_place){char level_row[224]{};sprintf_s(level_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-place-level.flag\",\"on\":false,\"refused\":\"%s\"}\n",
                                !fog?"no-rt-fog.flag (the place's reference is the traced fog's)":fog_identity?"rt-fog-identity.flag (its reference stands for the means)":"no-rt-fog-place.flag (the level is the place's reference's)");Log(level_row);}
                            if(ModuleFlag(L"rt-fog-roof-cells.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-roof-cells.flag\",\"on\":false,\"refused\":\"retired (the roof pre-pass the default since I-0144 12.1 suite 9; no-rt-fog-roof-cells.flag the per-ray test)\"}\n");   // the pre-pass step review's L2, as rt-fog-place.flag
                            if(ModuleFlag(L"rt-fog-place.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-place.flag\",\"on\":false,\"refused\":\"retired (the place's reference the default since D-0335; no-rt-fog-place.flag the way back)\"}\n");
                            uint32_t fog_view=0;
                            if(WitnessToolsAllowed())for(uint32_t fog_index=1;fog_index<=10 && !fog_view;++fog_index){wchar_t fog_name[32]{};swprintf_s(fog_name,L"rt-fog-view-%u.flag",fog_index);if(ModuleFlag(fog_name))fog_view=fog_index;}
                            renderer.rt_fog=fog;renderer.rt_fog_identity=fog_identity;renderer.rt_fog_view=fog_view;renderer.rt_fog_uniform=fog_uniform;renderer.rt_fog_albedo_free=fog_free || fog_place;renderer.rt_fog_place_level=fog_place_level;renderer.rt_fog_place.store(fog_place,std::memory_order_release);
                            renderer.rt_fog_g0=fog_g0;renderer.rt_fog_no_cull=fog_no_cull;renderer.rt_fog_local=fog_local;renderer.rt_fog_local_cutscene=fog_local_cutscene;renderer.rt_fog_local_dose=fog_local_dose;renderer.rt_fog_local_unshadowed=fog_local_unshadowed;renderer.rt_fog_fail_once=fog_fail_once;renderer.rt_fog_dump=fog_dump;if(fog_dump_asked && !fog_dump)Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-dump.flag\",\"on\":false,\"refused\":\"no rt-view.flag (its pictures name the dump)\"}\n");renderer.rt_fog_history=fog_history;renderer.rt_fog_rate=fog_rate;renderer.rt_fog_density=fog_density;renderer.rt_fog_near=fog_near;renderer.rt_fog_g6=fog_g6;renderer.rt_fog_noise=fog_noise;renderer.rt_fog_noise_strong=fog_noise_strong;renderer.rt_fog_ground=fog_ground;renderer.rt_fog_self_shadow=fog_self_shadow;renderer.rt_fog_dust=fog_dust;renderer.rt_fog_motes=fog_motes;renderer.rt_fog_mote_gain=fog_motes?mote_gain:0u;renderer.rt_fog_far_light=fog_far_light;renderer.rt_fog_mote_strict=fog_mote_strict;renderer.rt_fog_contrast=fog_contrast;renderer.rt_fog_covered=fog_covered;renderer.rt_fog_mist=fog_mist;renderer.rt_fog_mist_by_place=fog_mist && !mist_asked;renderer.rt_fog_mist_snap=!mist_fade;renderer.rt_fog_roof_cells=fog_mist && !bounded(L"no-rt-fog-roof-cells.flag");   /* I-0144 12.1 suite 9: the pre-pass play's default with the mist (cellsab: the whole frame within two launches' noise at Firelink, some Road cross pairs past the same arm's, INFERRED the wind's phase; 0.09 to 0.35 % of the cells differ from the per-ray test; roofcells: 0.19 to 0.22 ms saved behind the old flag), the per-ray roof test behind no-rt-fog-roof-cells.flag */renderer.rt_fog_roof_check=renderer.rt_fog_roof_cells.load() && bounded(L"rt-fog-roof-check.flag");   /* the roof step review's M3/M4: fog_roof's values against fog_solve's own, counted (native_rt_fog_reference) */   // I-0144 12.1 suite 8's final review H1: the step the default again, the fade's look not seen in play (a teleport's load takes the new level whole: part border2); rt-fog-mist-fade.flag (bounded, with the mist by place) fades
                                {const bool cards_asked=bounded(L"rt-fog-sun-cards-pass.flag"),cards_pass=cards_asked && fog;renderer.rt_fog_sun_cards_opaque=!cards_pass;   /* I-0144 12.1 (D-0348): the fog's sun stopped by the cards by default; the flag gives back the sun pass's card share, a bounded run's test tool, refused without the traced fog */
                                if(cards_asked)Log(cards_pass?"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-sun-cards-pass.flag\",\"on\":true}\n":"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-sun-cards-pass.flag\",\"on\":false,\"refused\":\"no traced fog (no-rt-fog.flag)\"}\n");}
                            // I-0144 5c.1 (PLAN-5C; rt-fog-forward.flag, a bounded run's test tool, off by default): the bounded forward rows' fog colour from the traced fog, through the probes' path. Needs the traced fog and the probes.
                            // I-0149 T7 (DESIGN-T7 §6, lane A's side; rt-path-medium.flag, a bounded run's test tool): fog_solve_medium also writes the paths' three volumes (kRtFogPathMedium, fog_path), read by the
                            // paths' legs (lane B's FogLeg); with rt-path.flag accepted (the integrator, rt_path above) and the traced fog; refused, a row, otherwise.
                            {const bool path_medium_asked=ModuleFlag(L"rt-path-medium.flag");
                                const char* path_medium_refusal=!WitnessToolsAllowed()?"not a bounded run":!fog?"no-rt-fog.flag (the paths' medium is the traced fog's)":!renderer.rt_path.load()?"without an accepted rt-path.flag (the paths' legs read it)":nullptr;
                                renderer.rt_path_medium=path_medium_asked && !path_medium_refusal;
                                if(path_medium_asked){char path_medium_row[224]{};sprintf_s(path_medium_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium.flag\",\"on\":%s%s%s%s}\n",
                                    path_medium_refusal?"false":"true",path_medium_refusal?",\"refused\":\"":"",path_medium_refusal?path_medium_refusal:"",path_medium_refusal?"\"":"");Log(path_medium_row);}
                                // I-0149 T7a's positive witness (rt-path-medium-witness.flag, a bounded run's test tool): kRtPathMediumWitness in the integrator's flags, so that each leg
                                // FogLeg fogs is drawn as its difference against DS3's forward fog (rt_reflect.hlsl's PathMediumWitness), the integrator's other light out; only with
                                // rt-path-medium accepted (else no leg is fogged: refused, a row), not beside rt-effects-witness (its step review's L2), only with rt-gi-mean.flag (the fixes' review L5), its reading: the sums
                                // (PathStore's GiMean takes the witness as the integrator's light, before RR and the composite: the step review's H1, M2).
                                if(ModuleFlag(L"rt-path-medium-witness.flag")){const char* witness_refusal=!WitnessToolsAllowed()?"not a bounded run":!renderer.rt_path_medium.load()?"without an accepted rt-path-medium.flag (no leg fogged by the medium)":
                                        renderer.rt_effects_witness.load()?"with rt-effects-witness.flag (both draw over the specular legs)":
                                        !renderer.rt_gi_mean.load()?"without rt-gi-mean.flag (its sums are the witness's reading; the screen mixes the other passes in)":nullptr;
                                    if(!witness_refusal)renderer.rt_path_flags.fetch_or(kRtPathMediumWitness,std::memory_order_relaxed);
                                    char witness_row[224]{};sprintf_s(witness_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-witness.flag\",\"on\":%s%s%s%s}\n",
                                        witness_refusal?"false":"true",witness_refusal?",\"refused\":\"":"",witness_refusal?witness_refusal:"",witness_refusal?"\"":"");Log(witness_row);}
                                // I-0149 T7a (DESIGN-T7 §2.3 (a), rt-path-medium-ref.flag, a bounded run's test tool): the reference arm, kRtPathMediumRef in the integrator's flags (FogLeg with K = 32 and
                                // each tap's sun traced); only with rt-path-medium accepted (else no leg is fogged: refused, a row). D-0348: the reference's traced cell sun takes the fog's own card share
                                // (fog_path.w, RtPathMediumRows: 0 by default, the sun pass's with rt-fog-sun-cards-pass.flag), the cells' V's.
                                if(ModuleFlag(L"rt-path-medium-ref.flag")){const char* ref_refusal=!WitnessToolsAllowed()?"not a bounded run":renderer.rt_ser.load()?"with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":!renderer.rt_path_medium.load()?"without an accepted rt-path-medium.flag (no leg fogged by the medium)":nullptr;
                                    if(!ref_refusal){renderer.rt_path_flags.fetch_or(kRtPathMediumRef,std::memory_order_relaxed);ds3native::rt_path_medium_arms.store(true);}   // path_trace and path_glass with the arms (rt_scene.h)
                                    // lane B's third thread: "banks":"traced", the reference's banks' sun its ray times m.z / a.a (rt_reflect.hlsl), so its runs are told from block F's;
                                    // D-0348's M1 step review L2: "cell_sun":"fog" and "cards" (the fog's card share its cell sun takes: "stop" 0, "pass" the sun pass's, RtSunCardShare of the probe, itself 0 with
                                    // no-rt-sun-foliage), so its runs are told from earlier builds'; the configuration's, written on a refused row too (read "on" first)
                                    char ref_row[288]{};sprintf_s(ref_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-ref.flag\",\"banks\":\"traced\",\"cell_sun\":\"fog\",\"cards\":\"%s\",\"on\":%s%s%s%s}\n",
                                        renderer.rt_fog_sun_cards_opaque.load(std::memory_order_relaxed)?"stop":"pass",ref_refusal?"false":"true",ref_refusal?",\"refused\":\"":"",ref_refusal?ref_refusal:"",ref_refusal?"\"":"");Log(ref_row);}
                                // I-0149 T7a (rt-path-medium-ref-sun.flag, a bounded run's test tool): the reference's cross arm, kRtPathMediumRefSun (its traced sun at T7a's K,
                                // rt_reflect.hlsl's RT_PATH_MEDIUM_REF_SUN); only with the reference arm accepted (the bit is read beside it alone), else refused, a row.
                                if(ModuleFlag(L"rt-path-medium-ref-sun.flag")){const char* sun_refusal=!WitnessToolsAllowed()?"not a bounded run":!(renderer.rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumRef)?"without an accepted rt-path-medium-ref.flag (the cross arm is the reference's)":nullptr;
                                    if(!sun_refusal)renderer.rt_path_flags.fetch_or(kRtPathMediumRefSun,std::memory_order_relaxed);
                                    char sun_row[224]{};sprintf_s(sun_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-ref-sun.flag\",\"on\":%s%s%s%s}\n",
                                        sun_refusal?"false":"true",sun_refusal?",\"refused\":\"":"",sun_refusal?sun_refusal:"",sun_refusal?"\"":"");Log(sun_row);}
                                // I-0149 T7b (DESIGN-T7 §4, rt-path-medium-out.flag, a bounded run's test tool): kRtPathMediumOut, the outside part of each leg (one traced sun
                                // visibility on its strata, rt_reflect.hlsl's RT_PATH_MEDIUM_OUT), compiled in the arms' builds alone: with rt-path-medium accepted and SER off, else refused, a row.
                                if(ModuleFlag(L"rt-path-medium-out.flag")){const char* out_refusal=!WitnessToolsAllowed()?"not a bounded run":renderer.rt_ser.load()?"with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":!renderer.rt_path_medium.load()?"without an accepted rt-path-medium.flag (no leg fogged by the medium)":nullptr;
                                    if(!out_refusal){renderer.rt_path_flags.fetch_or(kRtPathMediumOut,std::memory_order_relaxed);ds3native::rt_path_medium_arms.store(true);}
                                    char out_row[224]{};sprintf_s(out_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-out.flag\",\"on\":%s%s%s%s}\n",
                                        out_refusal?"false":"true",out_refusal?",\"refused\":\"":"",out_refusal?out_refusal:"",out_refusal?"\"":"");Log(out_row);}
                                // I-0149 T7c (DESIGN-T7 §5, rt-path-medium-legs.flag, a bounded run's test tool): kRtPathMediumLegs, the matter alone on the diffuse legs and the legs past
                                // the first reflected one (rt_reflect.hlsl's FogLegMatter), compiled in the arms' builds alone: with rt-path-medium accepted and SER off, else refused, a row.
                                if(ModuleFlag(L"rt-path-medium-legs.flag")){const char* legs_refusal=!WitnessToolsAllowed()?"not a bounded run":renderer.rt_ser.load()?"with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":!renderer.rt_path_medium.load()?"without an accepted rt-path-medium.flag (no medium on the legs)":nullptr;
                                    if(!legs_refusal){renderer.rt_path_flags.fetch_or(kRtPathMediumLegs,std::memory_order_relaxed);ds3native::rt_path_medium_arms.store(true);}
                                    char legs_row[224]{};sprintf_s(legs_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-legs.flag\",\"on\":%s%s%s%s}\n",
                                        legs_refusal?"false":"true",legs_refusal?",\"refused\":\"":"",legs_refusal?legs_refusal:"",legs_refusal?"\"":"");Log(legs_row);}
                                // I-0149 T7d (DESIGN-T7 §0, §7, rt-path-medium-water.flag, a bounded run's test tool): the water's mirror programme from rt_reflect_water_medium (its leg
                                // through FogLeg on a frame whose constants carry the medium's rows, EncodeRtWater's RtPathMediumWaterRows), set before the warm-up makes kind 2; with
                                // rt-path-medium accepted and the traced water's mirror on (rt_water), else refused, a row. A pixel shader of its own: SER's libraries untouched.
                                if(ModuleFlag(L"rt-path-medium-water.flag")){const char* water_refusal=!WitnessToolsAllowed()?"not a bounded run":!renderer.rt_path_medium.load()?"without an accepted rt-path-medium.flag (no volumes for the water's leg)":
                                        !renderer.rt_water.load()?"without the traced water's mirror (rt_water off)":nullptr;
                                    if(!water_refusal)ds3native::rt_path_medium_water.store(true);
                                    char water_row[224]{};sprintf_s(water_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-water.flag\",\"on\":%s%s%s%s}\n",
                                        water_refusal?"false":"true",water_refusal?",\"refused\":\"":"",water_refusal?water_refusal:"",water_refusal?"\"":"");Log(water_row);}
                                // I-0149 T7d's positive witness (rt-path-medium-water-witness.flag, a bounded run's test tool; the water repeat, RESULT-13-T7M): the water's mirror draws each leg
                                // FogLeg fogs as PathMediumWitness against DS3's forward fog (RtPathMediumWaterRows sets its bit in the water's own constants); only with rt-path-medium-water accepted
                                // (else no water leg is fogged by the medium: refused, a row). The integrator's flags untouched (rt-path-medium-witness.flag is the integrator's own).
                                if(ModuleFlag(L"rt-path-medium-water-witness.flag")){const char* wwit_refusal=!WitnessToolsAllowed()?"not a bounded run":!ds3native::rt_path_medium_water.load()?"without an accepted rt-path-medium-water.flag (no water leg fogged by the medium)":nullptr;
                                    if(!wwit_refusal)ds3native::rt_path_medium_water_witness.store(true);
                                    char wwit_row[224]{};sprintf_s(wwit_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-water-witness.flag\",\"on\":%s%s%s%s}\n",
                                        wwit_refusal?"false":"true",wwit_refusal?",\"refused\":\"":"",wwit_refusal?wwit_refusal:"",wwit_refusal?"\"":"");Log(wwit_row);}
                                // I-0149 T7a (DESIGN-T7 §2.3 (b), rt-path-medium-eye.flag, a bounded run's test tool): the eye arm, kRtPathMediumEye (PathMediumEye in place of the pixel's paths, drawn as the
                                // witness draws a leg); only with the witness accepted (its sums are the reading), not beside the reference arm (FogLeg would run the
                                // reference's estimator along the eye's ray: the final review's L5), else refused, a row.
                                if(ModuleFlag(L"rt-path-medium-eye.flag")){const char* eye_refusal=!WitnessToolsAllowed()?"not a bounded run":renderer.rt_ser.load()?"with SER on (path_ser's libraries are built without the arms: no-rt-ser.flag)":!(renderer.rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumWitness)?"without an accepted rt-path-medium-witness.flag (its sums are the eye arm's reading)":
                                        (renderer.rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumRef)?"with rt-path-medium-ref.flag (the eye arm reads T7a's estimator)":
                                        (renderer.rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumOut)?"with rt-path-medium-out.flag (T7b's outside light would take the eye's ray; the eye arm reads T7a's estimator)":nullptr;
                                    if(!eye_refusal){renderer.rt_path_flags.fetch_or(kRtPathMediumEye,std::memory_order_relaxed);ds3native::rt_path_medium_arms.store(true);}
                                    char eye_row[224]{};sprintf_s(eye_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-path-medium-eye.flag\",\"on\":%s%s%s%s}\n",
                                        eye_refusal?"false":"true",eye_refusal?",\"refused\":\"":"",eye_refusal?eye_refusal:"",eye_refusal?"\"":"");Log(eye_row);}}
                            const bool fog_forward_asked=bounded(L"rt-fog-forward.flag");
                            const char* fog_forward_refusal=!fog?"no-rt-fog.flag (the forward rows' lit fog is the traced fog's)":!renderer.rt_probes.load()?"no-rt-probes.flag (the forward rows' fog rides the probes)":
                                fog_identity?"rt-fog-identity.flag (the identity's deferred fog takes J_ref, the forward rows the means: step review 18's L1)":
                                fog_place?"the place's reference (D-0335: the deferred fog takes it, the forward rows J_ref; no-rt-fog-place.flag for this tool)":nullptr;
                            renderer.rt_fog_forward=fog_forward_asked && !fog_forward_refusal;renderer.rt_fog_forward_asked=renderer.rt_fog_forward.load();   // step review 18's M1: asked stays when a failure turns the tool off
                            if(renderer.rt_fog_forward.load())Log("{\"event\":\"native_rt_fog_forward\",\"on\":true,\"test_on\":\"rt-fog-forward.flag\"}\n");
                            else if(fog_forward_asked){char forward_row[256]{};sprintf_s(forward_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-forward.flag\",\"on\":false,\"refused\":\"%s\"}\n",fog_forward_refusal);Log(forward_row);}
                            // I-0144 5c.2 (PLAN-5C; rt-fog-effects.flag, a bounded run's test tool, off by default): the effects' cbFog from the traced fog's cell states,
                            // read through rt-fog-forward's fog probes (12_scene_collect's ApplyNativeRtFogEffect, offered by effect_draw at the upload).
                            const bool fog_effects_asked=bounded(L"rt-fog-effects.flag");
                            const char* const fog_effects_refusal=!renderer.rt_fog_forward.load()?"no rt-fog-forward (the effects' fog reads its fog probes)":nullptr;
                            native_rt_fog_effects=fog_effects_asked && !fog_effects_refusal;
                            if(native_rt_fog_effects.load())Log("{\"event\":\"native_rt_fog_effects\",\"on\":true,\"test_on\":\"rt-fog-effects.flag\"}\n");
                            else if(fog_effects_asked){char effects_row[200]{};sprintf_s(effects_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-effects.flag\",\"on\":false,\"refused\":\"%s\"}\n",fog_effects_refusal);Log(effects_row);}
                            // I-0144 5c.3 (PLAN-5C; rt-fog-veil-sky.flag and rt-fog-veil-water.flag, bounded runs' test tools, off by default): the opaque sky's and the water surface's fog moved after their draw (fog_veil, the forward block).
                            // Each needs the traced fog and is refused with rt-fog-identity (its deferred fog takes J_ref, the veil's the means: the forward tool's L1). A refusal is a native_test_flag row, a tool on a native_rt_fog_veil row.
                            for(const bool water:{false,true}){const wchar_t* const flag_name=water?L"rt-fog-veil-water.flag":L"rt-fog-veil-sky.flag";const char* const flag_text=water?"rt-fog-veil-water.flag":"rt-fog-veil-sky.flag";
                                const bool asked=bounded(flag_name);
                                const char* const refusal=!fog?"no-rt-fog.flag (the veil is the traced fog's)":fog_identity?"rt-fog-identity.flag (the identity's deferred fog takes J_ref, the veil's the means)":nullptr;
                                const bool on=asked && !refusal;(water?renderer.rt_fog_veil_water:renderer.rt_fog_veil_sky)=on;(water?renderer.rt_fog_veil_water_asked:renderer.rt_fog_veil_sky_asked)=on;
                                if(on){char veil_row[200]{};sprintf_s(veil_row,"{\"event\":\"native_rt_fog_veil\",\"mode\":\"%s\",\"on\":true,\"test_on\":\"%s\"}\n",water?"water":"sky",flag_text);Log(veil_row);}
                                else if(asked){char veil_row[256]{};sprintf_s(veil_row,"{\"event\":\"native_test_flag\",\"flag\":\"%s\",\"on\":false,\"refused\":\"%s\"}\n",flag_text,refusal);Log(veil_row);}}
                            const bool fog_sampling=WitnessToolsAllowed();renderer.rt_fog_sampling=fog_sampling;   // the albedo sampling (readback, scan, native_rt_fog_rho / _reference / _sets): a bounded run's diagnostic, none in play
                            if(fog){char fog_row[1024]{};sprintf_s(fog_row,"{\"event\":\"native_rt_fog\",\"on\":true,\"default\":\"D-0335\",\"law\":\"%s\",\"g\":%g,\"history\":%u,\"rate\":%u,\"albedo_bound\":%g,\"view\":%u,\"identity\":%s,\"no_cull\":%s,\"sampling\":%s,\"local\":%s,\"local_cutscene\":%s,\"local_shadowed\":%s,\"local_dose\":%g,\"fail_once\":%s,\"noise\":%s,\"noise_strong\":%s,\"ground\":%s,\"self_shadow\":%s,\"matter_mode\":%u,\"dump\":%s,\"density\":%g,\"near\":%g,\"place\":%s,\"place_level\":%s,\"dust\":%u,\"motes\":%s,\"mote_gain\":%u,\"mote_strict\":%s,\"far_light\":%s,\"contrast\":%s,\"covered\":%s,\"mist\":%u,\"mist_by_place\":%s,\"roof_cells\":%s,\"roof_check\":%s,\"mist_fade\":%s}\n",
                                    fog_uniform?"uniform":"authored",fog_g0?0.0:fog_g6?double(kRtFogG6):double(kRtFogG),fog_history,fog_rate,(fog_free || fog_place)?double(kRtFogAlbedoFree):double(kRtFogAlbedoBound),fog_view,fog_identity?"true":"false",fog_no_cull?"true":"false",fog_sampling?"true":"false",fog_local?"true":"false",fog_local_cutscene?"true":"false",fog_local && !fog_local_unshadowed?"true":"false",fog_local?double(RtFogLocalDose(fog_local_dose<<kRtFogLocalDoseShift)):0.0,fog_fail_once?"true":"false",fog_noise?"true":"false",fog_noise_strong?"true":"false",fog_ground?"true":"false",fog_self_shadow?"true":"false",renderer.RtFogMatterMode(),fog_dump?"true":"false",double(fog_density),double(fog_near),fog_place?"true":"false",fog_place_level?"true":"false",fog_dust,fog_motes?"true":"false",fog_motes?mote_gain:0u,fog_mote_strict?"true":"false",fog_far_light?"true":"false",fog_contrast?"true":"false",fog_covered?"true":"false",fog_mist,fog_mist && !mist_asked?"true":"false",renderer.rt_fog_roof_cells.load()?"true":"false",renderer.rt_fog_roof_check.load()?"true":"false",mist_fade?"true":"false");Log(fog_row);   // 12.1 suite 8 (the roof step review's M2): fog_roof's flag taken
                                if(mist_fade_asked && !mist_fade){char fade_row[220]{};sprintf_s(fade_row,"{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-mist-fade.flag\",\"on\":false,\"refused\":\"%s\"}\n",!fog_mist?mist_off:"a fixed mist level (the fade is the place level's)");Log(fade_row);}   // the final review M3; the fixes' step review L3: the mist's cause as the level rows (mist_off)
                                if(!fog_mist && bounded(L"no-rt-fog-roof-cells.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-roof-cells.flag\",\"on\":false,\"refused\":\"the mist is off (no pre-pass: the roof test is the mist's and the banks')\"}\n");
                                if(!renderer.rt_fog_roof_cells.load() && bounded(L"rt-fog-roof-check.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-roof-check.flag\",\"on\":false,\"refused\":\"without the pre-pass (it compares fog_roof's values)\"}\n");}
                            else{Log("{\"event\":\"native_rt_fog\",\"on\":false,\"test_off\":\"no-rt-fog.flag\"}\n");   // the roof fixes' review L3: the roof flags refused without the traced fog too
                                if(bounded(L"no-rt-fog-roof-cells.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"no-rt-fog-roof-cells.flag\",\"on\":false,\"refused\":\"no traced fog\"}\n");
                                if(bounded(L"rt-fog-mist-fade.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-mist-fade.flag\",\"on\":false,\"refused\":\"no traced fog\"}\n");   // the final review M3
                                if(bounded(L"rt-fog-roof-check.flag"))Log("{\"event\":\"native_test_flag\",\"flag\":\"rt-fog-roof-check.flag\",\"on\":false,\"refused\":\"no traced fog\"}\n");}}
                        char level_row[320]{};sprintf_s(level_row,"{\"event\":\"native_rt_level\",\"level\":\"%s\",\"bounces\":%u,\"reference\":%s,\"rt_light_grid\":%s,\"roulette\":%s,\"local_scale\":%.0f,\"local_physical\":%g,\"emissive_bits\":%u,\"fail_magenta\":%s}\n",pt?"pt":"rt",pt?bounces:1u,pt && reference?"true":"false",grid?"true":"false",
                            pt && bounces>1 && !reference && roulette?"true":"false",double(renderer.rt_local_scale.load()),double(renderer.rt_local_physical.load()),renderer.rt_emissive_bits.load(),renderer.rt_fail_magenta.load()?"true":"false");Log(level_row);}
                    // I-0123 RR-a: DLSS Ray Reconstruction in place of DLSS on the traced frames (the player's option: the settings' rr off,
                    // or no-rr.flag, keeps DLSS Super Resolution; it runs only where Streamline's RR is ready, which the first DLSS frame's
                    // row and a latch's row tell).
                    if(rt_usable){const bool rr=NativeRrRequested();renderer.rr=rr;native_rr_session.store(rr,std::memory_order_relaxed);
                        char rr_row[160]{};sprintf_s(rr_row,"{\"event\":\"native_rr\",\"on\":%s,\"ready\":%s}\n",rr?"true":"false",ds3native::streamline::RrReady()?"true":"false");Log(rr_row);}}
                // I-0144 tranche 5 (group A's step review, C.7): fog-no-contrast.flag, the main view's composite fogging with Contrast (rows 1.w and 4.w) zero, independent of the
                // rays and of rt-fog (read outside the rt_usable blocks above: the composite's copy needs neither).
                {const bool no_contrast=WitnessToolsAllowed() && ModuleFlag(L"fog-no-contrast.flag");renderer.fog_no_contrast=no_contrast;
                    if(no_contrast)Log("{\"event\":\"native_fog_no_contrast\",\"on\":true,\"test_on\":\"fog-no-contrast.flag\"}\n");}
                // I-0144 tranche 5b (D-0320): the traced fog's way back and its variants, and fog-no-contrast.flag, are bounded-run test tools: outside a bounded run a file present beside
                // the module is not read; a row for each so that a stale one in a play folder shows in the journal.
                if(!WitnessToolsAllowed())for(const wchar_t* name:{L"no-rt-fog.flag",L"rt-fog-identity.flag",L"rt-fog-uniform.flag",L"rt-fog-albedo-free.flag",L"rt-fog-g0.flag",L"rt-fog-no-cull.flag",
                    L"rt-fog-history-8.flag",L"rt-fog-history-32.flag",L"rt-fog-rate-2.flag",L"rt-fog-rate-4.flag",L"rt-fog-view-1.flag",L"rt-fog-view-2.flag",L"rt-fog-view-3.flag",
                    L"rt-fog-view-4.flag",L"rt-fog-view-5.flag",L"rt-fog-view-6.flag",L"rt-fog-view-7.flag",L"rt-fog-view-9.flag",L"rt-fog-view-10.flag",L"rt-fog-local.flag",L"no-rt-fog-local.flag",L"rt-fog-place-level.flag",L"rt-fog-local-100.flag",L"rt-fog-local-50.flag",L"rt-fog-local-25.flag",L"rt-fog-local-12.flag",L"rt-fog-local-unshadowed.flag",L"rt-fog-fail-once.flag",L"rt-fog-dump.flag",L"rt-fog-sun-cards-pass.flag",L"rt-fog-mist-fade.flag",L"no-rt-fog-roof-cells.flag",L"rt-fog-roof-check.flag",L"rt-fog-density-110.flag",L"rt-fog-density-125.flag",L"rt-fog-density-150.flag",L"rt-fog-density-200.flag",L"rt-fog-noise.flag",L"rt-fog-noise-strong.flag",L"rt-fog-ground.flag",L"rt-fog-self-shadow.flag",L"rt-fog-matter.flag",L"rt-fog-view-8.flag",L"rt-fog-near.flag",L"rt-fog-near-2.flag",L"rt-fog-forward.flag",L"rt-fog-effects.flag",L"rt-fog-veil-sky.flag",L"rt-fog-veil-water.flag",L"rt-fog-near-4.flag",L"rt-fog-g6.flag",L"no-rt-fog-place.flag",L"rt-fog-dust.flag",L"rt-fog-dust-2.flag",L"rt-fog-dust-4.flag",L"rt-fog-motes.flag",L"rt-fog-motes-4.flag",L"rt-fog-motes-16.flag",L"rt-fog-motes-fine.flag",L"rt-fog-far-light.flag",L"rt-fog-motes-strict.flag",L"no-rt-fog-contrast.flag",L"fog-bg-view-set.flag",L"fog-bg-cut-set.flag",L"no-rt-fog-mist.flag",L"rt-fog-covered.flag",L"rt-fog-mist.flag",L"rt-fog-mist-3.flag",L"rt-fog-mist-4.flag",L"rt-fog-mist-2.flag",L"fog-no-contrast.flag"})
                    if(ModuleFlag(name)){std::string flag;for(const wchar_t* c=name;*c;++c)flag.push_back(static_cast<char>(*c));
                        Log(("{\"event\":\"native_test_flag\",\"flag\":\""+flag+"\",\"on\":false,\"refused\":\"not a bounded run\"}\n").c_str());}
                // Only the runner places the flag: a validation run without the layer would report 0 errors unvalidated (with
                // pix-capture.flag the layer is never turned on and the runner records such a run as without it: I-0117 T7).
                if(debug_layer && !gpu.DebugLayerActive())Refuse("debug_layer_requested_unavailable");
                // I-0072 (D-0172, ER-PIPELINE-STUDY): the device's pipeline cache next to the module: its precompile list
                // (native-pipelines.v3.psc), read at this start and written when it changed; the listed pipelines are compiled at
                // once on worker threads (below normal priority) while the game boots, so the frames find them in memory. A
                // pipeline's name is its whole description, so one list serves every module, adapter, driver, WARP and the debug
                // layer. No driver library (I-0113 gap 4: its loaded pipelines sampled their static samplers as point samplers).
                // The v1 files (names without the root signature) are removed. no-pipeline-library.flag (a historical name) keeps the cache in memory only (A/B).
                // FIXED(I-0113 gap 4 pipeline cache, 2026-10-30): the .v3.psc pipeline list, no library file (its witness at this key's
                //   full mark in backend.cpp). D-0317.
                {std::wstring list;
                    if(const auto folder=ModuleSibling(L"");!folder.empty()){
                        list=folder+L"native-pipelines.v3.psc";DeleteFileW((folder+L"native-pipelines.v1.library").c_str());DeleteFileW((folder+L"native-pipelines.v1.library.names").c_str());}
                    const bool enabled=!ModuleFlag(L"no-pipeline-library.flag");
                    Pipelines().Open(renderer.CpuIngressDevice().device.Get(),list,enabled);
                    const unsigned workers=std::clamp(std::thread::hardware_concurrency()/4u,1u,4u);Pipelines().Precompile(workers);const auto stats=Pipelines().Stats();
                    // I-0132 R12d: not under WARP (the step review's M2: minutes of compiles a bounded run's close would wait for).
                    if(native_rt_scene.load(std::memory_order_relaxed) && !warp)StartNativeWarm(renderer.CpuIngressDevice().device.Get(),renderer.rt_path.load(),renderer.rt_fog.load(),renderer.rt_ao.load(std::memory_order_acquire));else native_warm_finished=true;   // D-0349's final review M1, L3: the integrator's kinds, not SER's
                    char list_row[256]{};
                    sprintf_s(list_row,"{\"event\":\"native_pipeline_list\",\"enabled\":%s,\"open\":%s,\"list_loaded\":%s,\"list_bytes\":%llu,\"records\":%llu,\"pruned\":%llu,\"precompile_workers\":%u}\n",
                        enabled?"true":"false",stats.open?"true":"false",stats.list_loaded?"true":"false",static_cast<unsigned long long>(stats.list_bytes),
                        static_cast<unsigned long long>(stats.records),static_cast<unsigned long long>(stats.pruned),workers);Log(list_row);}
                // R13 cR3/cR6: every frame job runs on the native render worker (W2 pumped post wait, 30 s deadline) and the
                // world frame is prepared there (cR5), by default since cR6 (D-0168); inline-render.flag (runner -InlineRender)
                // runs the jobs inline in Clear() as before cR3, inline-prepare.flag (-InlinePrepare) prepares on the engine thread.
                {const bool requested=!ModuleFlag(L"inline-render.flag"),prepare=!ModuleFlag(L"inline-prepare.flag");const std::wstring module_folder=ModuleSibling(L"");
                    if(requested){native_ui_build_current=renderer.PrimitiveBuildCurrent();render_worker=warp?new RenderWorker(RenderWorker::Options{600000,true}):new RenderWorker;render_worker->Start();renderer.SetRenderThread(render_worker->ThreadId());   // I-0084: a 600 s deadline for WARP's slow frames
                        native_prepare_on_worker=prepare;
                        // I-0088 P1: the UI display worker (no pumping: the owner joins it within the frame, holding no lock);
                        // no-ui-worker.flag (A/B) prepares the UI in the render step as before.
                        if(!ModuleFlag(L"no-ui-worker.flag")){ui_display_worker=new RenderWorker(RenderWorker::Options{warp?600000ul:30000ul,false,L"ds3-native-ui"});ui_display_worker->Start();}
                        // I-0088 P2: the collect's side worker (the effect record beside the walk); no-collect-side.flag (A/B) records inline.
                        if(!ModuleFlag(L"no-collect-side.flag")){collect_side_worker=new RenderWorker(RenderWorker::Options{warp?600000ul:30000ul,false,L"ds3-native-side"});collect_side_worker->Start();}
                        // I-0132 R11g: the collect's rays worker (the rays' walk beside the main walk); no-rays-aside.flag (A/B) walks inline.
                        // Only with twelve hardware threads and up (the final review's L10, as the recording pool: measured on sixteen).
                        if(!ModuleFlag(L"no-rays-aside.flag") && std::thread::hardware_concurrency()>=12){collect_rays_worker=new RenderWorker(RenderWorker::Options{warp?600000ul:30000ul,false,L"ds3-native-rays"});collect_rays_worker->Start();}}
                    // I-0074 point 3c: the G-buffer recorded in chunks on the recording pool unless no-record-chunks.flag (A/B).
                    renderer.SetRecordChunks(!ModuleFlag(L"no-record-chunks.flag"));
                    {char chunk_row[160]{};sprintf_s(chunk_row,"{\"event\":\"native_record_chunks_mode\",\"enabled\":%s,\"pool_workers\":%zu}\n",
                        ModuleFlag(L"no-record-chunks.flag")?"false":"true",RecordingPool().Workers());Log(chunk_row);}
                    char thread_row[200]{};sprintf_s(thread_row,"{\"event\":\"native_render_thread\",\"enabled\":%s,\"thread\":%lu,\"owner\":%lu,\"wait\":\"W2\",\"prepare_on_worker\":%s}\n",
                        requested?"true":"false",requested?render_worker->ThreadId():0ul,GetCurrentThreadId(),native_prepare_on_worker?"true":"false");Log(thread_row);
                    if(renderer.PresentTearing())Log("{\"event\":\"native_present_tearing\",\"enabled\":true}\n");   // I-0088 P0 (original-unlock.flag)
                    if(requested && ModuleFlag(L"sample-profile-load.flag"))native_sample_start_frame=1;
                    // I-0074: sample-profile-start.txt next to the module (a world frame number, written by the series runner for
                    // one run) starts the sampler at that frame, 75,000 samples a thread, as the load flag does from the first.
                    // I-0079: an optional second number, the presented-frame mark at which sampling ends and the samples are written.
                    bool start_file=false;uint64_t sample_end_mark=~0ull;
                    if(requested && !module_folder.empty()){std::wifstream start(module_folder+L"sample-profile-start.txt");uint64_t frame{};
                        if(start && (start>>frame) && frame){native_sample_start_frame=frame;start_file=true;uint64_t end{};if(start>>end && end)sample_end_mark=end;}}
                    if(requested && (ModuleFlag(L"sample-profile.flag") || native_sample_start_frame==1 || start_file)){
                        const auto output=JournalSibling(L"sample-profile.txt");
                        const std::array<sampling::Thread,2> threads{{{owner_thread,"owner"},{render_worker->ThreadId(),"worker"}}};
                        const bool started=sampling::Start(output,threads,native_sample_active,native_sample_start_frame==1 || start_file?75000:30000,&native_sample_mark,sample_end_mark);
                        native_sample_loaders.store(started,std::memory_order_release);
                        if(started)WorkPool::worker_hook.store(&SamplePoolThread,std::memory_order_release);   // I-0077: the pool workers too
                        // I-0097: with sample-ds3-threads.flag, every thread DS3 itself started is sampled too (AddDs3SampledThreads).
                        if(started && ModuleFlag(L"sample-ds3-threads.flag")){
                            char ds3_row[120]{};sprintf_s(ds3_row,"{\"event\":\"native_sample_ds3_threads\",\"added\":%u}\n",AddDs3SampledThreads(threads));Log(ds3_row);}
                        char sample_row[120]{};sprintf_s(sample_row,"{\"event\":\"native_sample_profile\",\"started\":%s}\n",started?"true":"false");Log(sample_row);}}
                // cD6: the slot count the renderer opened its frame ring with.
                Log(renderer.FrameSlots()==2?"{\"event\":\"native_frame_ring\",\"slots\":2}\n":"{\"event\":\"native_frame_ring\",\"slots\":1}\n");
                // C4-2: the main view keeps its prepared draws (no-persistent-draws.flag absent; any slot count).
                {char kept_row[200]{};sprintf_s(kept_row,"{\"event\":\"native_persistent_draws_mode\",\"enabled\":%s,\"flag_off\":%s,\"slots\":%u,\"sweep_prepares\":8}\n",
                    !native_kept_draws_disabled?"true":"false",
                    native_kept_draws_disabled?"true":"false",renderer.FrameSlots());Log(kept_row);}
                LogNativeAdapter();StartNativeMemoryBallast();   // I-0084: video-memory-budget-mb.txt only (announced runs)
                output_width=start_width;output_height=start_height;   // Fable review: the engine's size S (above), not the clamped client
            }
            opened=true;
            StartNativeBorderless();   // I-0076: borderless.flag
            InitializeNativeCommonImages();
            std::array<wchar_t,32768> executable{};
            const auto chars=GetModuleFileNameW(nullptr,executable.data(),static_cast<DWORD>(executable.size()));
            if(!chars || chars>=executable.size())Refuse("primitive_program_executable_path");
            std::ifstream original(std::filesystem::path(executable.data()),std::ios::binary|std::ios::ate);
            if(!original || original.tellg()!=std::streamoff{88960032})Refuse("primitive_program_executable_extent");
            std::vector<uint8_t> original_bytes(88960032);original.seekg(0);
            if(!original.read(reinterpret_cast<char*>(original_bytes.data()),static_cast<std::streamsize>(original_bytes.size())) ||
               frame::DecodeOriginalPrimitiveProgramBank(original_bytes,{1,1},primitive_programs)!=frame::PrimitiveProgramStatus::Ready)
                Refuse("primitive_program_original_cpu_admission");
            char programs_row[224]{};sprintf_s(programs_row,"{\"event\":\"native_primitive_programs_cpu_owned\",\"programs\":%zu,\"mode\":3,\"original_gpu_objects\":false,\"pipelines_ready\":false}\n",primitive_programs.ProgramCount());Log(programs_row);
        } else if(GetCurrentThreadId()!=owner_thread) { Refuse("bootstrap_thread_changed"); }
        Clear();
        if(!cpu_registered){InitializeNativeSimulationTime();RegisterCpuService(step);}
    } catch(const std::exception& e) {NativeFailure(e.what());}
}
void __fastcall Views(void* step) noexcept {
    if(control->mode==bootstrap::Mode::Reference) {view_original(step);return;}
    try {
        if(control->stop) {Close();return;}
        if(!opened || !cpu_registered || GetCurrentThreadId()!=owner_thread)Refuse("native_view_owner_unavailable");
        InterlockedIncrement64(&control->phase_calls);Observe(step,"native_views","enter");
        const auto receiver=reinterpret_cast<uintptr_t>(step);uintptr_t repository{};BYTE state{};
        if(!Read(receiver+0xE8,&repository,8) || !repository || !Read(repository+0x70,&state,1))Refuse("view_shader_repository_unavailable");
        if(state!=4)return;
        int current{},progress{};BYTE pending{};uintptr_t table{},callback{};
        if(!Read(receiver+0x50,&current,4) || !Read(receiver+0x54,&progress,4) || !Read(receiver+0x58,&pending,1) ||
            current<0 || current>=19 || progress!=current || pending || view_system_owned ||
            !Read(receiver+0x10,&table,8) || !Read(table+static_cast<uintptr_t>(current)*16,&callback,8) ||
            callback!=image+0xD59E20)Refuse("native_view_phase_mismatch");
        uint32_t width{},height{};frame::window::WindowSnapshot window{};
        // R13 cR3 (X4): the renderer's view state is read with the render worker idle (quiesced before the lock).
        if(render_worker)render_worker->Quiesce();
        {
            std::lock_guard<std::mutex> submission(gpu_submissions);
            if(!renderer.ReadStartupView(width,height))Refuse("native_view_not_resident");
        }
        if(render_worker)render_worker->Resume();
        // Fable review: the window is compared with the client recorded at start (the presenter may be the engine's size S,
        // which DXGI stretches into a smaller client), so only a real window change refuses.
        if(!frame::window::SnapshotWindow(reinterpret_cast<void*>(image),0,window) ||
            window.client_width!=start_client_width || window.client_height!=start_client_height)Refuse("native_view_window_extent_changed");
        (void)width;(void)height;
        // The common renderer owns the main loading view and its presentation.
        // Original nine-context/GX view graph globals stay null. Additional
        // scene views belong to native pass composition when actual work arrives.
        view_system_owned=true;
        char row[320]{};sprintf_s(row,"{\"event\":\"native_view_system_owned\",\"width\":%u,\"height\":%u,\"views\":1,\"shader_repository_state\":%u,\"scene_ready\":false,\"legacy_graph\":false}\n",width,height,state);Log(row);
        reinterpret_cast<Phase>(image+0xD5B250)(step);*reinterpret_cast<BYTE*>(receiver+0x58)=1;
        Observe(step,"native_views","leave");
    } catch(const std::exception& e) {NativeFailure(e.what());}
}
void RequestCpuResources(void* step) {
    const auto receiver=reinterpret_cast<uintptr_t>(step);
    int current{},progress{};BYTE pending{};uintptr_t table{},callback{},manager{},vtable{},submit{};
    uintptr_t slots[5]{};
    if(!Read(receiver+0x50,&current,4) || !Read(receiver+0x54,&progress,4) || !Read(receiver+0x58,&pending,1) ||
        current<0 || current>=19 || progress!=current || pending ||
        !Read(receiver+0x10,&table,8) || !Read(table+static_cast<uintptr_t>(current)*16,&callback,8) ||
        callback!=image+0xD59E90 || !Read(receiver+0x100,&slots[0],8) || !Read(receiver+0x120,&slots[1],8) ||
        !Read(receiver+0x148,&slots[2],24) || slots[0] || slots[1] || slots[2] || slots[3] || slots[4])
        Refuse("cpu_resource_request_phase_mismatch");
    if(!Read(image+0x47559C8,&manager,8) || !manager || !Read(manager,&vtable,8) ||
        !Read(vtable+0x18,&submit,8) || submit<image)Refuse("cpu_resource_manager_unavailable");
    // Steam protects these two CPU functions on disk. Pins come from separate
    // authenticated original observations, and are checked only after unpacking.
    for(const auto& pin:loaded_request_pins)
        if(!CodeIs(image+pin.rva,pin.length,pin.sha256))
            Refuse("loaded_cpu_request_identity_mismatch");
    char manager_row[192]{};sprintf_s(manager_row,"{\"event\":\"cpu_resource_manager\",\"vtable_rva\":%llu,\"submit_rva\":%llu}\n",
        static_cast<unsigned long long>(vtable-image),static_cast<unsigned long long>(submit-image));Log(manager_row);
    using Request=uintptr_t(__fastcall*)(uintptr_t,const wchar_t*,uintptr_t);
    const auto request=[&](DWORD rva,const wchar_t* name,const char* family,int index) {
        const auto handle=reinterpret_cast<Request>(image+rva)(manager,name,0);
        if(!handle)Refuse("cpu_resource_request_returned_null");
        char row[256]{};sprintf_s(row,"{\"event\":\"cpu_resource_requested\",\"family\":\"%s\",\"index\":%d,\"entry_rva\":%lu,\"handle\":%llu,\"native_ready\":false}\n",
            family,index,rva,static_cast<unsigned long long>(handle));Log(row);
        return handle;
    };
    *reinterpret_cast<uintptr_t*>(receiver+0x100)=request(0x506320,reinterpret_cast<const wchar_t*>(image+0x2959500),"shader",0);
    // Preserve the real callback's overwrite; do not manufacture an extra ref.
    *reinterpret_cast<uintptr_t*>(receiver+0x100)=request(0x506450,reinterpret_cast<const wchar_t*>(image+0x2959550),"debug_shader",0);
    *reinterpret_cast<uintptr_t*>(receiver+0x120)=request(0x5052F0,reinterpret_cast<const wchar_t*>(image+0x29595A0),"mtd",0);
    for(const uint32_t index:{1u,2u,3u,4u,5u,12u,6u,10u}) {
        struct EngineString { BYTE inline_bytes[16];uint64_t length,capacity;uintptr_t allocator;BYTE flag;BYTE pad[7]; };
        static_assert(sizeof(EngineString)==0x30);
        EngineString name{};
        const auto result=reinterpret_cast<void*(__fastcall*)(void*,uint32_t)>(image+0xD27D30)(&name,index);
        if(result!=&name || name.length>256 || !name.allocator || name.capacity<name.length)
            Refuse("gparam_cpu_name_contract");
        uintptr_t chars=reinterpret_cast<uintptr_t>(name.inline_bytes);
        if(name.capacity>7)std::memcpy(&chars,name.inline_bytes,sizeof(chars));
        std::array<wchar_t,257> owned_name{};
        if(!Read(chars,owned_name.data(),static_cast<size_t>(name.length+1)*2) || owned_name[name.length])
            Refuse("gparam_cpu_name_unreadable");
        const auto handle=request(0x503E60,owned_name.data(),"gparam",static_cast<int>(index));
        if(name.capacity>7) {
            uintptr_t heap_vtable{},release{};
            if(!Read(name.allocator,&heap_vtable,8) || !Read(heap_vtable+0x68,&release,8) || !release)
                Refuse("gparam_cpu_name_heap_unavailable");
            reinterpret_cast<void(__fastcall*)(uintptr_t,uintptr_t)>(release)(name.allocator,chars);
        }
        auto vector=reinterpret_cast<uintptr_t*>(receiver+0x148);
        if(vector[1]==vector[2])reinterpret_cast<void(__fastcall*)(uintptr_t*,size_t)>(image+0x6120F0)(vector,1);
        if(!vector[0] || vector[1]<vector[0] || vector[1]>=vector[2])Refuse("gparam_cpu_vector_unavailable");
        *reinterpret_cast<uintptr_t*>(vector[1])=handle;vector[1]+=sizeof(uintptr_t);
    }
    cpu_resources_requested=true;
    Log("{\"event\":\"cpu_resources_requested\",\"count\":11,\"render_ready\":false,\"phase_advanced\":false}\n");
}
void __fastcall NativeUiFactory(uintptr_t manager) noexcept {
    try {
        if(!opened || !native_resource_consumers)Refuse("native_ui_factory_without_resource_services");
        const std::lock_guard<std::mutex> lock(ui_sessions_lock);
        if(const auto found=ui_sessions.find(manager);found!=ui_sessions.end()){
            uintptr_t hal{},loader{};
            if(!Read(manager+0x980,&hal,8) || !Read(manager+0x988,&loader,8) || hal!=found->second->Hal() || loader!=found->second->Loader())
                Refuse("native_ui_factory_owned_publication_changed");
            return; // A later genuine CPU job reaches the already owned factory.
        }
        // I-0137 (G5): the UI mesh items' growth, a row at each power of two from 4,096 live items.
        bootstrap::SetUiMeshItemsWitness([](size_t live){char row[96]{};sprintf_s(row,"{\"event\":\"native_ui_mesh_items\",\"live\":%zu}\n",live);Log(row);});
        auto session=std::make_shared<bootstrap::GameUiSession>(image,manager,textures,gpu,gpu_submissions,1,&Refuse);
        char row[256]{};sprintf_s(row,"{\"event\":\"native_ui_session_created\",\"manager\":%llu,\"hal\":%llu,\"loader\":%llu,\"thread\":%lu,\"legacy_gpu\":false}\n",
            static_cast<unsigned long long>(manager),static_cast<unsigned long long>(session->Hal()),
            static_cast<unsigned long long>(session->Loader()),GetCurrentThreadId());Log(row);
        ui_sessions.emplace(manager,std::move(session));
    }catch(const std::exception& e){char row[320]{};sprintf_s(row,"{\"event\":\"native_ui_session_failure\",\"message\":\"%s\"}\n",e.what());Log(row);Refuse("native_ui_session_creation_failed");}
}
void __fastcall NativeUiManagerDestroy(uintptr_t manager) noexcept {
    // Genuine normal UI teardown (E50160 -> E4D720 -> E59260 -> E586E0).
    // Its destructor releases HAL980 by shared release, wrapper978 by virtual0
    // and loader988 by virtual8 plus heap68. The native session owns HAL and
    // wrapper, so it withdraws all three publications first: the loader
    // through that same genuine contract, HAL/wrapper through their native
    // owners. The original destructor then retires its remaining CPU state.
    try {
        std::shared_ptr<bootstrap::GameUiSession> session;
        {const std::lock_guard<std::mutex> lock(ui_sessions_lock);
            if(const auto found=ui_sessions.find(manager);found!=ui_sessions.end()){session=std::move(found->second);ui_sessions.erase(found);}}
        if(session){
            std::unique_lock<std::timed_mutex> preparation(ui_frame_preparation_lock,std::defer_lock);
            if(!preparation.try_lock_for(std::chrono::seconds(2)))Refuse("native_ui_session_destroy_preparation_contended");
            session->Close();session.reset();
            uintptr_t wrapper{},hal{},loader{};
            if(!Read(manager+0x978,&wrapper,8) || !Read(manager+0x980,&hal,8) || !Read(manager+0x988,&loader,8) || wrapper || hal || loader)
                Refuse("native_ui_session_publications_retained");
            char row[256]{};sprintf_s(row,"{\"event\":\"native_ui_session_withdrawn\",\"manager\":%llu,\"thread\":%lu,\"boundary\":\"genuine_manager_destructor\"}\n",
                static_cast<unsigned long long>(manager),GetCurrentThreadId());Log(row);
        }
    }catch(const std::exception& e){char row[320]{};sprintf_s(row,"{\"event\":\"native_ui_session_withdraw_failure\",\"message\":\"%s\"}\n",e.what());Log(row);Refuse("native_ui_session_withdraw_failed");}
    ui_manager_destroy_original(manager);
}
// I-0137 (I-0120 G6 and A3's sequel, « skip the object and go on »): the original 140E49320 returns 0 when its manager makes no
// image from the texture (and when its 0x70-byte allocation fails). Natively the same answer, with a counted row, for an asset
// that has no resident native texture (a texture A3 left empty), for a holder of another class and for an image the UI set
// does not take because of what it is (its format) or of the set's bound (PrimitiveTextureLimit). The one caller, 140E48980
// (the repository's lookup by name), stores an image only when it is not 0, so a 0 is asked again at the next lookup. A refusal
// stays for the module's own failures (no session for the manager, a closed owner, a set that refuses an import it has room for).
// I-0137 (I-0120 A2, in part): a movie frame texture without its native target answers 0 the same way, not the SYSTEX_BLACK
// stand-in (D-0197) it took before: its witness (i66-native-i137-a2-black and -none, the character creation) met that case, the
// movie frame imported after the opening movie's close, and showed the creation screen alike afterwards with and without the
// stand-in (the transition's own frames not filmed). I-0140 tranche 9: a movie proxy without a frame (before its movie's open
// and after its close) imports its inner texture, as the original's (below; the credits' plate), which reverses that A2 case. I-0137 tranche 4: the menu offscreen proxy's stand-in removed too (it answers
// 0 and is asked again): the Status page and Load Game witness (i66-native-i137-t4-status) made 12 proxy targets and imported none
// without its target, as every current portrait run (tranche 3's final review).
uintptr_t __fastcall NativeUiTextureImport(uintptr_t,uintptr_t name,uintptr_t manager,uintptr_t holder) noexcept {
    if(!manager || !holder)return 0; // Original optional missing-source contract.
    uintptr_t source_image{},prefix{};
    try {
        uintptr_t table{},texture{},heap{},heap_table{},allocate{};
        if(!Read(holder,&table,8) || table!=image+0x29559E8 || !Read(holder+0x10,&texture,8)){NoteNativeSkip("ui_import_holder_family",holder);return 0;}
        auto resident=textures.Acquire(texture);
        // 1163: a menu offscreen model render's proxy (CSOffscreenGxTexture, vtable 14295DA78: SYSTEX_Menu_StatusBody,
        // _Profile00.., _ChrMake*) has no native image until its scene is built (Native1162: the Status screen stopped here):
        // the menu's import answers 0 until then (I-0120 A2, I-0137 tranche 4: no SYSTEX_BLACK stand-in).
        // 1165: a proxy whose scene NativeOffscreenSceneGraph built gets its own native target, cleared to the
        // view background (NativeOffscreenBackground, 1173) until the native offscreen draw renders into it.
        if(!resident){std::optional<NativeOffscreenProxy> owned;
            {const std::lock_guard hold(native_offscreen_lock);if(const auto found=native_offscreen_proxies.find(texture);found!=native_offscreen_proxies.end())owned=found->second;}
            if(owned){resident=textures.AdmitOffscreenTarget(texture,owned->width,owned->height,NativeOffscreenBackground(owned->gparam_id));
                static LONG64 reported{};if(InterlockedIncrement64(&reported)<=12){char row[200]{};
                    sprintf_s(row,"{\"event\":\"native_ui_offscreen_target\",\"width\":%u,\"height\":%u,\"offscreen_draw\":false}\n",owned->width,owned->height);Log(row);}}}
        // I-0140 (the credits' « MOVIE » plate, the tour's i139-t5-flag20-nat; a regression of I-0137 tranche 3, 2026-11-12): a movie
        // frame proxy (CSMovieGxTexture, vtable 1429A4968) has no native target before its movie's open and after its close
        // (NativeMoviePlayerClose retires it; between the open and the first frame the target is admitted cleared black, as the
        // original's forward is), and a 0 here left the
        // credits page without an image for the movie screen's per-update import to replace (the October witness
        // i66-native-2065-credits: the stand-in imported before the open, then the 1920x1080 target at each update). The original's
        // proxy forwards to its inner texture until its first frame (MENUS-MAP 9: +0x10, EADB80 sets it to [[144792E58]+0x60], the
        // texture D4A2D0 registers as « SYSTEX_BLACK »: READ, GhidraMCP 2026-11-15; its vt+0x20, EADCD0, answers [+0x18]+8 while a
        // frame is set and jumps to the inner texture's vt+0x20 otherwise, VERIFIED in its bytes), so E49320, which takes the
        // holder's vt+0x20 texture, imports that inner texture then: the same natively, the inner texture's native record, or the
        // native SYSTEX_BLACK common image when the inner one is that entry's. After the close too: the original's STEP_Finish_Play
        // EAF670 publishes a null frame (EADE50 clears +0x18), so the proxy forwards to its inner texture again (READ, 2026-11-15).
        // The menu offscreen proxy (295DA78, D6C250) forwards
        // the same way, but natively its 0 and the next lookup reach its own target (I-0137 tranche 4's Status witness), so left.
        // FIXED(I-0140 t9 movie plate, 2026-11-15): the credits; witness i140-e28: native_ui_movie_proxy_inner six rows before
        //   native_movie_open, then 14,544 UI imports, and the credits' stills at 10, 60 and 240 s show the DARK SOULS III title and the
        //   names where the tour's run showed the plate; also i66-native-i140-e29-charmake (creation screen drawn). D-0317.
        if(!resident && texture){uintptr_t proxy_table{},inner{};
            if(Read(texture,&proxy_table,8) && proxy_table==image+0x29A4968 && Read(texture+0x10,&inner,8) && inner){
                uintptr_t black_entry{},black{};if(Read(image+0x4792E58,&black_entry,8) && black_entry)Read(black_entry+0x60,&black,8);   // the step review's L1
                resident=textures.Acquire(inner);
                if(!resident && black && black==inner)
                    if(const auto common=AcquireNativeCommonImages())for(const auto& [system_name,record]:common->system)
                        if(system_name==L"SYSTEX_BLACK"){resident=record;break;}
                static LONG64 reported{};if(InterlockedIncrement64(&reported)<=8){char row[200]{};
                    sprintf_s(row,"{\"event\":\"native_ui_movie_proxy_inner\",\"inner_is_black\":%s,\"resident\":%s}\n",black && black==inner?"true":"false",resident?"true":"false");Log(row);}}}
        if(!resident || !resident->resident || !resident->content){
            // 1171 witness: which texture (its class and the imported name) is unavailable.
            static LONG64 unavailable{};if(InterlockedIncrement64(&unavailable)<=32){
            uintptr_t texture_table{};if(texture)Read(texture,&texture_table,8);
            std::array<wchar_t,64> wide{};std::array<char,64> narrow{};if(name){Read(name,wide.data(),sizeof(wide)-2);Read(name,narrow.data(),sizeof(narrow)-1);}
            std::string label;for(const auto ch:wide){if(!ch)break;label.push_back(ch>=32 && ch<127 && ch!='"' && ch!='\\'?static_cast<char>(ch):'?');}
            std::string bytes;for(const auto ch:narrow){if(!ch)break;bytes.push_back(ch>=32 && ch<127 && ch!='"' && ch!='\\'?ch:'?');}
            char row[512]{};sprintf_s(row,"{\"event\":\"native_ui_asset_unavailable\",\"texture\":%s,\"texture_table_rva\":%lld,\"record\":%s,\"name_wide\":\"%.60s\",\"name_narrow\":\"%.60s\"}\n",
                texture?"true":"false",texture_table?static_cast<long long>(texture_table-image):-1ll,resident?"true":"false",label.c_str(),bytes.c_str());Log(row);}
            NoteNativeSkip("ui_import_asset_unavailable",texture);return 0;}
        const char* not_taken="no_session";
        {const std::lock_guard<std::mutex> lock(ui_sessions_lock);
            for(const auto& [receiver,session]:ui_sessions){(void)receiver;
                if(session->TextureManager()==manager){source_image=session->ImportTexture(resident,&not_taken);break;}}}
        if(!source_image){
            // The data's reasons are skipped; the module's own (no session, a closed owner, a set refusing with room left) refuse.
            if(!std::strcmp(not_taken,"format")){NoteNativeSkip("ui_import_format_not_sampled",texture);return 0;}
            if(!std::strcmp(not_taken,"set_full")){NoteNativeSkip("ui_import_set_full",texture);return 0;}
            throw std::runtime_error(std::string("native UI imported image family: ")+not_taken);}
        if(!Read(image+0x4936CC0,&heap,8) || !Read(heap,&heap_table,8) || !Read(heap_table+0x50,&allocate,8))
            throw std::runtime_error("native UI import CPU heap");
        prefix=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,size_t,uintptr_t)>(allocate)(heap,0x70,0);
        if(!prefix){reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+0x1BB6D00)(source_image);NoteNativeSkip("ui_import_allocation_failed",texture);return 0;}
        const auto image_table=*reinterpret_cast<uintptr_t*>(source_image);
        const auto format=reinterpret_cast<uint32_t(__fastcall*)(uintptr_t)>(*reinterpret_cast<uintptr_t*>(image_table+0x20))(source_image);
        const std::array<uint32_t,2> size{resident->description.width,resident->description.height};
        // Actual CPU ImageSource/name construction and refcounts; the native
        // image supplies genuine CPU format/extent and a resident D3D12 lease.
        using Construct=uintptr_t(__fastcall*)(uintptr_t,uintptr_t,uint32_t,const uint32_t*,uint32_t,uintptr_t,uintptr_t);
        reinterpret_cast<Construct>(image+0xE478F0)(prefix,name,format,size.data(),0x100,source_image,0);
        reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+0x1BB6D00)(source_image);source_image=0;
        // I-0140 tranche 9's final review (L7): the movie screen imports its frame at every update (26,031 rows in October); its step
        // review (M1): MENUS-MAP's check counts these rows at a menu opening, so every import of a texture generation other than the
        // last one written keeps its row, and a repeat of the same generation one in every 1000; « n » numbers the imports.
        static std::atomic<uint64_t> imported_rows{},last_generation{~0ull};const auto imported_n=imported_rows.fetch_add(1)+1;
        if(last_generation.exchange(resident->generation)!=resident->generation || imported_n%1000==0){char row[280]{};sprintf_s(row,"{\"event\":\"native_ui_asset_image_imported\",\"n\":%llu,\"texture_generation\":%llu,\"width\":%u,\"height\":%u,\"format\":%u,\"shared_native_resource\":true,\"original_gpu_input\":false}\n",
            static_cast<unsigned long long>(imported_n),resident->generation,size[0],size[1],format);Log(row);}
        return prefix;
    }catch(const std::exception& error){
        if(source_image)reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+0x1BB6D00)(source_image);
        char row[320]{};sprintf_s(row,"{\"event\":\"native_ui_asset_import_error\",\"reason\":\"%s\"}\n",error.what());Log(row);
        Refuse("native_ui_asset_import_failed");
    }
}
void RegisterNativeCpuTextureScopes() {
    uintptr_t registry{},events{};
    if(!Read(image+0x4792F58,&registry,8) || !registry || !Read(image+0x4798338,&events,8) || !events)Refuse("native_cpu_texture_registry_unavailable");
    // D4A2D0 binds named render texture scopes to old GX's target array.
    // This CPU registry also already contains authored loaded texture scopes.
    // Retain the genuine scopes and only accept nonempty texture sources that
    // TextureIngress independently owns. Native render targets remain open.
    constexpr DWORD keys[]{0x2955558,0x2955578,0x2955598,0x29555B0,0x29555C8,0x29555E8,0x2955608,
        0x2955628,0x2955640,0x2955658,0x2955670,0x2955698,0x29556C8,0x29556E8};
    for(size_t n=0;n<std::size(keys);++n){
        const auto global=image+0x4792E50+n*8;uintptr_t prior{};
        if(!Read(global,&prior,8) || prior)Refuse("native_cpu_texture_scope_not_pristine");
        const auto scope=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,uintptr_t,uintptr_t)>(image+0xD4A120)(registry,image+keys[n],0);
        uintptr_t table{},holder{},sink{};
        const bool fields=scope && Read(scope,&table,8) && Read(scope+0x60,&holder,8) && holder && Read(holder+0x10,&sink,8);
        uintptr_t holder_table{},sink_table{};if(holder)Read(holder,&holder_table,8);if(sink)Read(sink,&sink_table,8);
        char row[512]{};sprintf_s(row,"{\"event\":\"native_cpu_texture_scope_state\",\"index\":%zu,\"scope\":%llu,\"fields_read\":%s,\"table_rva\":%llu,\"holder_table_rva\":%llu,\"sink\":%llu,\"sink_table_rva\":%llu}\n",
            n,static_cast<unsigned long long>(scope),fields?"true":"false",static_cast<unsigned long long>(table-image),
            static_cast<unsigned long long>(holder_table-image),static_cast<unsigned long long>(sink),static_cast<unsigned long long>(sink?sink_table-image:0));Log(row);
        if(!fields || (table!=image+0x2955DD8 && table!=image+0x2956900) || holder_table!=image+0x29559E8)
            Refuse("native_cpu_texture_scope_contract");
        if(sink){
            const auto owned=textures.Acquire(sink);
            if(sink_table!=image+0x3D1D528 || !owned || !owned->resident || !owned->content || !owned->resource)
                Refuse("native_cpu_texture_scope_source_not_owned");
        }
        *reinterpret_cast<uintptr_t*>(global)=scope;
    }
    Log("{\"event\":\"native_cpu_texture_scopes_registered\",\"scopes\":14,\"genuine_cpu_objects\":true,\"original_gpu_contexts\":false,\"native_render_targets_complete\":false}\n");
}
void PublishNativeSceneRoot() {
    uintptr_t prior{},heap{};
    if(!Read(image+0x4961B50,&prior,8) || prior || native_scene_root)Refuse("native_scene_root_not_pristine");
    if(!Read(image+0x4961B80,&heap,8) || !heap)Refuse("native_scene_root_heap");
    const auto storage=reinterpret_cast<uintptr_t(__fastcall*)(size_t,size_t,uintptr_t)>(image+0x1777A00)(0x53B0,0x10,heap);
    if(!storage)throw std::bad_alloc();
    // 213A0 calls 20350, whose code is encrypted at rest (overlay935): construct
    // only once its decrypted code is present.
    // Its first 18 decrypted bytes by their SHA-256 (D-0366: the game's bytes are not in the tree).
    if(!CodeIs(image+0x20350,18,"8EF986D6762251B5BD265E1462E9A9D13944184D56BEA164051E94F0561D91C2"))Refuse("native_scene_root_code_not_decrypted");
    reinterpret_cast<void(__fastcall*)(uintptr_t,uintptr_t)>(image+0x213A0)(storage,heap);
    uintptr_t published{},device[2]{};
    if(!Read(image+0x4961B50,&published,8) || published!=storage ||
       !Read(storage+0x4DD0,device,sizeof(device)) || device[0] || device[1])Refuse("native_scene_root_constructor");
    // Optimisation review (the per-instance SH, Native2243 against Reference2241): the global byte 144961ABC selects the probe
    // volumes' layout. The original's GX scene set-up D573B0 (from D59E90, not run natively) sets it to 1 once the root exists;
    // with it at 0 the map's probe volume (1D2D0 -> F3AA0) builds the other layout and keeps an empty bounding box, so the probe
    // pick 1D650 never overlaps it and every character and object lost its probe SH. Its readers (F3AA0, F47D0, F5840) are pure
    // CPU over the volume and the map's probe file. With picks found, 1D650 also sets the suppress bytes of the entities it
    // lights (E+0xA5D, item+0x71A), which the main walk honours as the original's views do (AdmitNativeModelCandidateBody).
    *reinterpret_cast<volatile uint8_t*>(image+0x4961ABC)=1;
    // Wave-1 closure (FOG-BYTE-4961ABD, Reference2311 / Native2312): D573B0 also sets the global byte 144961ABD to 1, for the
    // whole session and every zone; the engine's cbFog builder 14E900 then takes the height-fog factor from the fog set's
    // +0x18 instead of 1 / +0x14 with the sign of byte +0x1C. Left at 0 natively, the height fog took that other branch
    // (m45: -0.01 against the original's +0.01). D573B0's root fields +0x47F0..+0x4858 and +0x4E18
    // are read by the old renderer's 24740 only in the decompiled export (not run natively) and are not reproduced.
    *reinterpret_cast<volatile uint8_t*>(image+0x4961ABD)=1;
    // B5E00's CPU member +5368 (127010, read under the root's presence by E4460,
    // FB890 ...). +5358/+5360 (quality table and object) since 1255 (below); +20,
    // +4DF0..+4E08 and the display/device members are not built; every consumer
    // of +5360/+4E08 tests them.
    const auto allocate=[&](size_t bytes,size_t alignment){
        const auto object=reinterpret_cast<uintptr_t(__fastcall*)(size_t,size_t,uintptr_t)>(image+0x1777A00)(bytes,alignment,heap);
        if(!object)throw std::bad_alloc();return object;};
    uintptr_t root_heap{};if(!Read(storage+0x10,&root_heap,8) || root_heap!=heap)Refuse("native_scene_root_heap_member");
    *reinterpret_cast<uintptr_t*>(storage+0x5368)=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,uintptr_t)>(image+0x127010)(allocate(0x1F8,8),root_heap);
    // 1255 (I-0067 QUALITY-OBJECT-NATIVE Q1-Q2, Q5): +5358/+5360 as 220A0 builds them: the 0x24C quality table (219B0, a pure
    // CPU builder, into a scratch copy first: it writes 0x260 bytes), the levels 2 then eleven 3, and the 0x78 object
    // written from them (23790's rewrite) before both pointers are published (readers test the pointer, then read fields).
    {std::array<uint8_t,0x260> built{};reinterpret_cast<void(__fastcall*)(void*)>(image+0x219B0)(built.data());
        const auto table=allocate(bootstrap::QualityTableBytes,4),object=allocate(bootstrap::QualityObjectBytes,4);
        std::memcpy(reinterpret_cast<void*>(table),built.data(),bootstrap::QualityTableBytes);
        std::memset(reinterpret_cast<void*>(object),0,bootstrap::QualityObjectBytes);
        const std::array<int32_t,12> levels{2,3,3,3,3,3,3,3,3,3,3,3};
        if(!bootstrap::WriteQualityObject(reinterpret_cast<const uint8_t*>(table),levels,reinterpret_cast<uint8_t*>(object)))Refuse("native_quality_object_initial");
        std::memcpy(reinterpret_cast<void*>(storage+0x5320),levels.data(),sizeof(levels));std::memcpy(reinterpret_cast<void*>(storage+0x52F0),levels.data(),sizeof(levels));
        *reinterpret_cast<uint8_t*>(storage+0x5350)=0;
        *reinterpret_cast<uintptr_t*>(storage+0x5358)=table;*reinterpret_cast<uintptr_t*>(storage+0x5360)=object;
        Log("{\"event\":\"native_quality_object\",\"edge\":\"published\",\"levels\":[2,3,3,3,3,3,3,3,3,3,3,3]}\n");
        // O2: the snapshot follows the object from its publication, with the sampler bank of the current Texture selector:
        // the first collect after the root runs before the next render step and needs a bank to draw (review).
        NativeOptionSnapshot next;if(const auto current=AcquireNativeOptions())next=*current;
        next.levels=levels;std::memcpy(next.object.data(),reinterpret_cast<const void*>(object),next.object.size());next.object_valid=true;
        {uintptr_t settings{};std::array<int32_t,12> words{};const bool read=Read(image+0x4796298,&settings,8) && ReadNativeOptionLevels(settings,words);
            next.sampler_bank=NativeSamplerBankOf(read,static_cast<uint32_t>(words[0]));}
        PublishNativeOptions(std::move(next));}
    // 48B80 on +41C0: the genuine CPU constructors of its sub-objects, in its
    // order, on the manager's heap. Their GPU initializers (B27A0, 2FC10 ...
    // 187A50, 65790, 152050) are not run.
    struct Child {uint32_t offset;uint32_t bytes;uint32_t alignment;DWORD rva;};
    static constexpr Child children[]{
        {0x10,0xF0,0x10,0x17EF0},{0x18,0x2F8,8,0xB24E0},{0x20,0xA80,0x10,0x2F9B0},{0x28,0x270,0x10,0x366D0},
        {0x30,0x1E0,8,0x3AE30},{0xE8,0x260,8,0x3F720},{0x430,0x4D0,0x10,0x153FF0},{0x438,0x490,0x10,0x12DEE0},
        {0x440,0x180,8,0x44930},{0x448,0x238,8,0x1595C0},{0x450,0x300,0x10,0x15CC40},{0x458,0x400,8,0x161150},
        {0x460,0x3F0,0x10,0x1658D0},{0x468,0x2D0,0x10,0x169A20},{0x470,0x300,8,0x16CD30},{0x478,0x1D8,8,0x170E70},
        {0x480,0x268,8,0x1740B0},{0x488,0x1C8,8,0x177950},{0x490,0xAA8,8,0x17AAE0},{0x498,0x1B0,8,0x17DBE0},
        {0x4A0,0x2A0,0x10,0x180BA0},{0x4A8,0x268,8,0x183C90},{0x4D8,0x3F0,0x10,0x1877E0},{0x4B0,0x370,0x10,0x18ACA0},
        {0x4B8,0x1C0,8,0x18E480},{0x4C0,0x1F8,8,0x133490},{0x4C8,0x1B0,8,0x191470},{0x4D0,0x198,8,0x194330},
        {0x5C8,0x4F8,8,0x936E0}};
    const auto lighting=storage+0x41C0;uintptr_t lighting_heap{};
    if(!Read(lighting+8,&lighting_heap,8) || lighting_heap!=heap)Refuse("native_scene_root_lighting_heap");
    for(const auto& child:children){
        uintptr_t prior_child{};if(!Read(lighting+child.offset,&prior_child,8) || prior_child)Refuse("native_scene_root_child_not_pristine");
        const auto object=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,uintptr_t)>(image+child.rva)(allocate(child.bytes,child.alignment),lighting_heap);
        if(!object)Refuse("native_scene_root_child_constructor");
        *reinterpret_cast<uintptr_t*>(lighting+child.offset)=object;
    }
    reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+0x93CE0)(*reinterpret_cast<uintptr_t*>(lighting+0x5C8));
    // I-0140 (Friede's intro 45000000 crashed natively in its IngameDrawParam act): the GX parameter registry +0x5C8 (93CE0 sets
    // its 26 group slots +0x30..+0x94 to -1) has its slots written in the original by the 26 GPU initializers 48B80 calls after
    // 93CE0, each with the id 1F7090 returns for its group: the registry's size before its push, so the registration order (0 to 25;
    // 1F7090's 26 callers are those initializers, in 48B80's call order). Natively they do not run, so the slots stayed -1, and the
    // readers of the six slots +0x80..+0x94 that fall back to an uninitialised local (380A0, 387D0, 31A20, 3C900, 40DD0, 45CA0) wrote
    // +0x428/+0x490 out of bounds with it (the crash at 97600+0x1E). Those six are written here with the original's ids; the registry
    // stays empty (its groups' fields and editors are the initializers' work). Their 36 readers then: write +0x428/+0x490[id] and
    // insert keys in the maps +0x2E0/+0x330 (97600, 97740, 96560, 973C0, 6CAD0's bank +0x1C) as the original does, and find nothing in
    // +0x290/+0x2E0/+0x330/+0x3D8 to act on; the vectors +0x198+0x80 and +0x218 they index (1E1960, 1E1C20, 151810 ...) are filled by
    // the initializers' callees, so empty natively, and bounded; the registry's direct readers (964F0, 1F7D00, 1F72A0, 3F9E0) are only
    // the initializers. I-0140 tranche 5: the other 20 slots too. Their 80 readers (evidence/I-0140/ghidra-gx-slots20/slot_table.tsv)
    // are four a slot: the bind and its apply (reached only through 49D00, which BindNativeGparamScene replaces natively), the release
    // (through 49450, the children's release, INFERRED; whether it runs natively not read; its id indexes only the bounded, empty
    // +0x198+0x80 and +0x218) and the withdraw, inside 4A060, reachable natively (READ, not observed): D27040 (CE6350's layer-1 file
    // switch, LoadMapOverrideGparam 619BD0) and D26E40 (CE6230) take an area out of the holder's area list (written by the genuine
    // D26AB0 and D26C00) and call 4A060 without the +0x70 handle test D26800, D26DD0 and CDCCD0 make. With -1 each withdraw (Lens
    // Simulation's, 185280 through 4A060's tail, into 96B70) took a stale register or stack word as the group id and looked it up in the
    // map +0x2E0 that the six groups above fill: a stale word equal to one of their ids could clear that group's (area, bank) entry
    // (INFERRED). With the original's ids they find no node, no bind having run natively for those groups (READ, GhidraMCP:
    // evidence/I-0140/ghidra-gx-slots20/pilot-readings.md).
    // FIXED(I-0140 t1 cutscene crash, 2026-11-13): Friede's intro cutscene, the High Wall cutscene, Vordt's intro, the ending; witness i140-e1, i140-e2: Friede's intro 45000000 plays with no fault (native_gx_param_group_ids slots 6), Vordt's intro, the ending and the High Wall's 30000000 exit 0 with no fault, the face item names its FaceGen owner, Vordt's face shaded. D-0317.
    // FIXED(I-0140 t5 gx slots, 2026-11-14): no visible case named; witness i140-e13: exit 0, no fault, native_gx_param_group_ids slots 26, no native_gx_param_group_slot_not_reset, eight native_gparam_scene_binding rows; no player-visible witness. D-0317.
    {struct GroupSlot {uint32_t offset;int32_t id;};
        static constexpr GroupSlot slots[]{
            {0x88,0},{0x80,1},{0x84,2},{0x8C,3},{0x50,4},{0x30,5},{0x34,6},{0x3C,7},{0x54,8},{0x38,9},{0x4C,10},{0x48,11},{0x44,12},
            {0x40,13},{0x58,14},{0x74,15},{0x78,16},{0x7C,17},{0x94,18},{0x6C,19},{0x70,20},{0x90,21},{0x5C,22},{0x60,23},{0x64,24},{0x68,25}};
        static_assert(std::size(slots)==26);
        static_assert([]{uint32_t offsets{};uint32_t ids{};for(const auto& s:slots){if(s.offset<0x30 || s.offset>0x94 || (s.offset&3) || s.id<0 || s.id>25)return false;
            offsets|=1u<<((s.offset-0x30)/4);ids|=1u<<s.id;}return offsets==(1u<<26)-1 && ids==(1u<<26)-1;}(),"one id per slot, each slot once");
        const auto registry=*reinterpret_cast<uintptr_t*>(lighting+0x5C8);uint32_t written{};
        for(const auto& s:slots){int32_t slot{};if(!Read(registry+s.offset,&slot,4) || slot!=-1)Refuse("native_gx_param_group_slot_not_reset");
            *reinterpret_cast<int32_t*>(registry+s.offset)=s.id;++written;}
        char row[128]{};sprintf_s(row,"{\"event\":\"native_gx_param_group_ids\",\"slots\":%u,\"registry_groups\":0}\n",written);Log(row);}
    native_scene_root=storage;
    Log("{\"event\":\"native_scene_root_published\",\"genuine_class\":true,\"bytes\":21424,\"device\":false,\"display\":false,\"cpu_submanagers\":true,\"lighting_children\":29,\"gpu_initializers\":false}\n");
}
// 23410 (root frame update, from D57900 when the root exists): the root clock
// 126EA0 is genuine. The lighting manager's frame update 499C0 walks the old
// renderer pass objects (their GPU initializers never ran) and is an explicit
// omission: native passes own that work. +5368's 127240 and the device's
// 775C0 are GPU; 49622F8 is the old GX job owner (absent natively).
uint64_t native_scene_root_frames{};
void __fastcall NativeSceneRootFrame(uintptr_t root,float delta) noexcept {
    if(!root || root!=native_scene_root)Refuse("native_scene_root_frame_foreign");
    reinterpret_cast<void(__fastcall*)(uintptr_t,float)>(image+0x126EA0)(root+0x4E30,delta);
    if(++native_scene_root_frames==1){uintptr_t jobs{};Read(image+0x49622F8,&jobs,8);
        char row[256]{};sprintf_s(row,"{\"event\":\"native_scene_root_frame\",\"genuine_clock\":true,\"lighting_pass_update\":false,\"gx_jobs_present\":%s}\n",jobs?"true":"false");Log(row);}
}
void ConstructNativeResourceConsumers() {
    if(!native_scene_root)try{PublishNativeSceneRoot();}catch(const std::exception&){Refuse("native_scene_root_construction");}
    uintptr_t root{},heap{};
    if(!Read(image+0x4793348,&root,8) || !root || !Read(image+0x479C270,&heap,8) || !heap)Refuse("native_resource_root_unavailable");
    const auto construct=[&](size_t offset,size_t bytes,size_t alignment,DWORD rva){
        uintptr_t prior{};if(!Read(root+offset,&prior,8) || prior)Refuse("native_resource_child_not_pristine");
        const auto storage=reinterpret_cast<uintptr_t(*)(size_t,size_t,uintptr_t)>(image+0x1777A00)(bytes,alignment,heap);
        if(!storage)throw std::bad_alloc();
        const auto object=reinterpret_cast<uintptr_t(*)(uintptr_t)>(image+rva)(storage);
        if(object!=storage)Refuse("native_resource_cpu_constructor");
        *reinterpret_cast<uintptr_t*>(root+offset)=object;
    };
    // Genuine CPU prefixes/dictionaries consumed by later game tasks. Their
    // old GPU initialization methods are deliberately replaced by the native
    // shader/material/texture registries already serving real loading jobs.
    construct(0x50,0x14A0,0x10,0xD1E0A0);construct(0x58,0xCD0,0x10,0xD1ED70);
    construct(0x60,0x28,8,0xD6DE70);construct(0x68,0x30,8,0xD60ED0);
    {   // D573B0 also creates the model render manager +78: genuine CPU object
        // B1DC0(storage,heap) (vtable, heap, record pool header). Its GPU
        // initializer B1F60 -> B1E50 (400 old device queries 19C790 and two
        // old-API buffers +60/+68) is not run: occlusion queries and those
        // buffers are explicit initial omissions. The render service scene
        // (DFDAB0 -> DFEEB0 -> B2410 -> C9510) then builds its genuine drawable
        // scene from this manager when a world is entered (inventory917).
        uintptr_t prior{};if(!Read(root+0x78,&prior,8) || prior)Refuse("native_model_render_manager_not_pristine");
        const auto storage=reinterpret_cast<uintptr_t(*)(size_t,size_t,uintptr_t)>(image+0x1777A00)(0x70,8,heap);
        if(!storage)throw std::bad_alloc();
        const auto manager=reinterpret_cast<uintptr_t(*)(uintptr_t,uintptr_t)>(image+0xB1DC0)(storage,heap);
        if(manager!=storage)Refuse("native_model_render_manager_constructor");
        *reinterpret_cast<uintptr_t*>(root+0x78)=manager;
        Log("{\"event\":\"native_model_render_manager_cpu\",\"genuine_cpu_object\":true,\"occlusion_queries\":0,\"legacy_gpu_buffers\":false}\n");
    }
    ConstructNativeModelResolver(root,heap);
    RegisterNativeCpuTextureScopes();
    native_resource_consumers=true;
    Log("{\"event\":\"native_resource_consumers\",\"cpu_children\":4,\"native_asset_registries\":true,\"ui_factory_armed\":true,\"legacy_graph_constructed\":false,\"world_passes_complete\":false}\n");
}
void CompleteNativeResourcePhase(void* step) {
    const auto receiver=reinterpret_cast<uintptr_t>(step);
    uintptr_t service{};
    if(!Read(receiver+0x140,&service,8) || !service)Refuse("native_resource_continuation_services");
    //2355720/3A4AC0 initialize the optional debug-font D3D11 pipeline.
    //Keep that absent feature unpublished in this initial native build. The
    //game's actual Scaleform font loader is independent and remains required.
    Log("{\"event\":\"native_optional_visual_deferred\",\"family\":\"debug_font\",\"legacy_gpu_created\":false}\n");
    // I-0105 tranche 10: D59E90's root snow members (global_snow_a, _n, _r, _s; StoreNativeSurfaceTextures).
    {uintptr_t repository{};if(!Read(image+0x4792F58,&repository,8) || !repository)Refuse("native_surface_textures_repository_missing");
        StoreNativeSurfaceTextures(repository,{image+0x29595D8,image+0x2959638,image+0x29595F8,image+0x2959618});}
    // Genuine loading and actual native resource consumers are now available.
    // C8 enables native frame callbacks; it does not promise complete visuals.
    *reinterpret_cast<BYTE*>(service+0xC8)=1;
    reinterpret_cast<Phase>(image+0xD5B250)(step);*reinterpret_cast<BYTE*>(receiver+0x58)=1;
    Log("{\"event\":\"native_resources_completed\",\"native_frame_callbacks\":true,\"phase_advanced\":true,\"visual_coverage_complete\":false}\n");
}
void __fastcall ObserveNativeCpuWait(void* step) noexcept {
    if(control->stop && control->closed)return;
    static uint64_t previous=~uint64_t{},samples{};
    const auto receiver=reinterpret_cast<uintptr_t>(step);
    constexpr size_t offsets[]{0xC8,0xE0,0xE8,0xF0,0xF8,0x110,0x118,0x128,0x130,0x138};
    uint64_t states{};std::array<BYTE,10> values{};
    for(size_t n=0;n<values.size();++n){uintptr_t handle{};
        if(!Read(receiver+offsets[n],&handle,8) || (handle && !Read(handle+0x70,&values[n],1)))Refuse("native_cpu_wait_field_unreadable");
        if(!handle)values[n]=0xF;states|=uint64_t(values[n]&0xF)<<(n*4);
    }
    if(states!=previous && samples++<16){previous=states;char row[512]{};
        sprintf_s(row,"{\"event\":\"native_cpu_wait\",\"states_c8_e0_e8_f0_f8_110_118_128_130_138\":[%u,%u,%u,%u,%u,%u,%u,%u,%u,%u],\"missing_value\":15}\n",
            values[0],values[1],values[2],values[3],values[4],values[5],values[6],values[7],values[8],values[9]);Log(row);
    }
    // Recovered D5AAC0 is solely the genuine CPU resource-ready conjunction
    //and phase advancement; it contains no legacy rendering operation.
    cpu_wait_original(step);
}
void __fastcall NativeMainServicesStep(void* step) noexcept {
    try {
        if(control->stop && control->closed)return;
        if(!opened || !native_resource_consumers)return;
        uintptr_t cpu_service{},menus{},heap{};const auto task=reinterpret_cast<uintptr_t>(step);uint32_t current{};
        if(!Read(task+0x50,&current,4) || current!=7 || !Read(image+0x49647A0,&cpu_service,8) ||
           !Read(image+0x4763258,&menus,8) || !Read(image+0x479C258,&heap,8) || !heap)Refuse("native_main_services_contract");
        if(!cpu_service || !menus){static bool reported{};if(!reported){reported=true;char row[256]{};
            sprintf_s(row,"{\"event\":\"native_main_services_wait\",\"cpu49647a0_present\":%s,\"menus_present\":%s}\n",cpu_service?"true":"false",menus?"true":"false");Log(row);}return;}
        const auto ensure=[&](DWORD global,size_t bytes,DWORD ctor){uintptr_t object{};
            if(!Read(image+global,&object,8))Refuse("native_main_service_global_unreadable");
            if(object)return;
            const auto storage=reinterpret_cast<uintptr_t(__fastcall*)(size_t,size_t,uintptr_t)>(image+0x1777A00)(bytes,8,heap);
            if(!storage)throw std::bad_alloc();object=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(image+ctor)(storage);
            if(object!=storage)Refuse("native_main_service_constructor");*reinterpret_cast<uintptr_t*>(image+global)=object;
        };
        const auto call=[&](DWORD rva){reinterpret_cast<void(__fastcall*)()>(image+rva)();};
        const auto service=[&](DWORD global,DWORD rva){uintptr_t object{};
            if(!Read(image+global,&object,8) || !object)Refuse("native_main_cpu_service_missing");
            reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+rva)(object);
        };
        // Preserve EDF140's actual CPU initialization after real native and
        // CPU dependencies. 4799C98 is the native SFX manager (NativeSfxStartup).
        ensure(0x4751560,1,0x450370);ensure(0x47957B8,0xE8,0xDEEDD0);
        call(0xEDE120);ensure(0x4795348,0x18,0xDE9860);call(0x627760);
        const auto sound=reinterpret_cast<uintptr_t(__fastcall*)()>(image+0x814B50)();
        if(!sound)Refuse("native_main_audio_service_missing");reinterpret_cast<void(__fastcall*)(uintptr_t)>(image+0x8153B0)(sound);
        service(0x477DA08,0x82AF80);service(0x489D9B8,0xEE1460);service(0x489C7A8,0xEBF740);
        service(0x479B870,0x12C73DF);call(0xEDE0D0);
        reinterpret_cast<Phase>(image+0xEDF9B0)(step);*reinterpret_cast<BYTE*>(task+0x58)=1;
        Log("{\"event\":\"native_main_services_completed\",\"genuine_cpu_initializers\":true,\"sfx_visuals_present\":false,\"fake_sfx_manager\":false}\n");
    }catch(const std::exception& e){char row[320]{};sprintf_s(row,"{\"event\":\"native_main_services_failure\",\"message\":\"%s\"}\n",e.what());Log(row);Refuse("native_main_services_failed");}
}
void __fastcall NativeMainGraphicsWait(void* step) noexcept {
    if(control->stop && control->closed)return;
    if(!opened || !native_resource_consumers || !view_system_owned)return;
    const auto task=reinterpret_cast<uintptr_t>(step);uint32_t current{};uintptr_t other{};
    if(!Read(task+0x50,&current,4) || current!=4 || !Read(task+0x250,&other,8) || !other)Refuse("native_main_graphics_wait_contract");
    // Original EDF460 checks GX-root98 plus the genuine auxiliary CPU task.
    // Replace only graphics availability with actual native services. Keep
    // that independent CPU dependency and original MainStep advancement.
    if(!reinterpret_cast<bool(__fastcall*)(uintptr_t)>(image+0xDAE640)(other))return;
    reinterpret_cast<Phase>(image+0xEDF9B0)(step);*reinterpret_cast<BYTE*>(task+0x58)=1;
    Log("{\"event\":\"native_main_graphics_wait_completed\",\"native_services\":true,\"cpu_dependency_ready\":true,\"legacy_root_flag_written\":false,\"world_visuals_complete\":false}\n");
}
void __fastcall NativeUiStartupTask(void* step,uintptr_t frame) noexcept {
    try {
        if(control->stop && control->closed)return;
        if(!opened || !native_resource_consumers)return;
        const auto task=reinterpret_cast<uintptr_t>(step);uint32_t current{};uintptr_t container{},manager{};
        if(!Read(task+0x50,&current,4) || current!=1 || !Read(image+0x4798EF8,&container,8) || !container ||
           !Read(container+8,&manager,8) || !manager)Refuse("native_ui_startup_task_contract");
        // E500C0's legacy renderer wait is replaced by actual native startup
        // services. Preserve the CPU factory, real task counter and update.
        // No original readiness object/bit is synthesized or consulted.
        NativeUiFactory(manager);
        ui_task_progress_original(step);
        char row[256]{};sprintf_s(row,"{\"event\":\"native_ui_startup_completed\",\"task\":%llu,\"frame\":%llu,\"thread\":%lu,\"legacy_ready\":false}\n",
            static_cast<unsigned long long>(task),static_cast<unsigned long long>(frame),GetCurrentThreadId());Log(row);
        float delta{};
        if(!Read(frame+8,&delta,4) || !std::isfinite(delta))Refuse("native_ui_frame_delta_unreadable");
        reinterpret_cast<void(__fastcall*)(uintptr_t,uintptr_t)>(image+0xE4DD70)(container,frame);
    }catch(const std::exception& e){char row[320]{};sprintf_s(row,"{\"event\":\"native_ui_startup_failure\",\"message\":\"%s\"}\n",e.what());Log(row);Refuse("native_ui_startup_failed");}
}
void __fastcall WaitUiCpuConsumers(void* step,uintptr_t frame) noexcept {
    if(control->stop && control->closed)return;
    uintptr_t menus{},container{};
    if(!Read(image+0x4763258,&menus,8) || !Read(image+0x4798EF8,&container,8))Refuse("native_ui_cpu_consumers_unreadable");
    if(menus){ui_consumers_original(step,frame);return;}
    //765630 acknowledges the genuine CPU menu/input controller created by
    //EDED40 ->763C10. Preserve that dependency instead of faking its object.
    static bool reported{};if(!reported){reported=true;Log("{\"event\":\"native_ui_wait_cpu_controller\",\"global_rva\":74855000,\"fake_controller\":false}\n");}
    if(container)reinterpret_cast<void(__fastcall*)(uintptr_t,uintptr_t)>(image+0xE4DD70)(container,frame);
}
void __fastcall ObserveUiTaskProgress(void* step) noexcept {
    uintptr_t expected{};const auto receiver=reinterpret_cast<uintptr_t>(step);
    if(!ui_startup_task.compare_exchange_strong(expected,receiver) && expected!=receiver)
        Refuse("native_ui_progress_foreign_task");
    ui_task_progress_original(step);
    static LONG64 samples{};const auto count=InterlockedIncrement64(&samples);
    if(count<=16){uint32_t current{},pending{};const auto task=reinterpret_cast<uintptr_t>(step);
        if(!Read(task+0x50,&current,4) || !Read(task+0x54,&pending,4))Refuse("native_ui_task_counter_unreadable");
        char row[256]{};sprintf_s(row,"{\"event\":\"native_ui_task_progress\",\"task\":%llu,\"current\":%u,\"pending\":%u,\"return_rva\":%llu,\"thread\":%lu}\n",
            static_cast<unsigned long long>(task),current,pending,static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(_ReturnAddress())-image),GetCurrentThreadId());Log(row);
    }
}
void __fastcall NativeUiTaskDispatch(void* step,uintptr_t frame) noexcept {
    census::Note(census::UiTaskDispatch);   // R13 cR0
    const auto task=ui_startup_task.load(std::memory_order_acquire);
    // Before the first genuine E50820 progress event identifies the UI task,
    // cover the initial dispatcher scope too. Later foreign tasks retain their
    // original CPU dispatch and are outside this UI lifetime qualification.
    if(task && task!=reinterpret_cast<uintptr_t>(step)){ui_task_dispatch_original(step,frame);return;}
    if(control->stop)return;
    active_ui_dispatches.fetch_add(1,std::memory_order_acq_rel);
    struct Release {~Release(){active_ui_dispatches.fetch_sub(1,std::memory_order_acq_rel);}} release;
    // Close can win before the increment, but cannot race an admitted scope.
    if(control->stop)return;
    ui_task_dispatch_original(step,frame);
}
}  // namespace
