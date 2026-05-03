#include "Overlay.hpp"
#include "Renderer.hpp"
#include "Globals.hpp"
#include "MenuUI.hpp"
#include "ESPUI.hpp"
#include "CaseUI.hpp"
#include "SkinUI.hpp"

#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <MinHook.h>
#include <imgui.h>
#include <imgui_impl_win32.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

using PresentFn    = HRESULT(WINAPI*)(IDXGISwapChain*, UINT, UINT);
using ResizeFn     = HRESULT(WINAPI*)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
static PresentFn   oPresent = nullptr;
static ResizeFn    oResize  = nullptr;
static WNDPROC     oWndProc = nullptr;

static LRESULT CALLBACK HkWndProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    if (m == WM_KEYDOWN && wp == VK_INSERT) cfg::menu_open = !cfg::menu_open;
    if (cfg::menu_open && ImGui_ImplWin32_WndProcHandler(h, m, wp, lp)) return 1L;
    return CallWindowProcW(oWndProc, h, m, wp, lp);
}

static HRESULT WINAPI HkPresent(IDXGISwapChain* sc, UINT sync, UINT flags) {
    if (!renderer::g_ready) {
        if (renderer::Init(sc)) {
            oWndProc = (WNDPROC)SetWindowLongPtrW(renderer::g_hwnd, GWLP_WNDPROC, (LONG_PTR)HkWndProc);
            // Latch screen size for ESP/aim math
            RECT r; if (GetClientRect(renderer::g_hwnd, &r)) {
                cfg::screen_w = r.right - r.left; cfg::screen_h = r.bottom - r.top;
            }
        }
    }
    if (renderer::g_ready) {
        renderer::NewFrame();
        ui::DrawESP();
        if (cfg::menu_open) {
            ui::DrawMenu();
            ui::DrawSkin();
            ui::DrawCase();
        }
        renderer::EndFrame();
    }
    return oPresent(sc, sync, flags);
}

static HRESULT WINAPI HkResize(IDXGISwapChain* sc, UINT bc, UINT w, UINT h,
                               DXGI_FORMAT f, UINT flags) {
    if (renderer::g_rtv) { renderer::g_rtv->Release(); renderer::g_rtv = nullptr; }
    HRESULT hr = oResize(sc, bc, w, h, f, flags);
    if (renderer::g_dev) {
        ID3D11Texture2D* back = nullptr;
        sc->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&back);
        if (back) { renderer::g_dev->CreateRenderTargetView(back, nullptr, &renderer::g_rtv); back->Release(); }
        if (w && h) { cfg::screen_w = (int)w; cfg::screen_h = (int)h; }
    }
    return hr;
}

// Spin a dummy swapchain to read vtable
static bool GrabVTable(void** present, void** resize) {
    WNDCLASSEXW wc{ sizeof(wc) }; wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"_dummy_x";
    RegisterClassExW(&wc);
    HWND h = CreateWindowW(wc.lpszClassName, L"x", WS_OVERLAPPED, 0, 0, 100, 100,
                           nullptr, nullptr, wc.hInstance, nullptr);
    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount = 1; sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.OutputWindow = h;
    sd.SampleDesc.Count = 1; sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    D3D_FEATURE_LEVEL lvl;
    IDXGISwapChain* sc = nullptr; ID3D11Device* d = nullptr; ID3D11DeviceContext* c = nullptr;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        nullptr, 0, D3D11_SDK_VERSION, &sd, &sc, &d, &lvl, &c))) {
        DestroyWindow(h); UnregisterClassW(wc.lpszClassName, wc.hInstance); return false;
    }
    void** vt = *(void***)sc;
    *present = vt[8];   // Present
    *resize  = vt[13];  // ResizeBuffers
    sc->Release(); c->Release(); d->Release();
    DestroyWindow(h); UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return true;
}

namespace overlay {
bool Init() {
    if (MH_Initialize() != MH_OK) return false;
    void *p = nullptr, *r = nullptr;
    if (!GrabVTable(&p, &r)) return false;
    MH_CreateHook(p, &HkPresent, (LPVOID*)&oPresent);
    MH_CreateHook(r, &HkResize,  (LPVOID*)&oResize);
    MH_EnableHook(MH_ALL_HOOKS);
    return true;
}
void Shutdown() {
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();
    if (renderer::g_hwnd && oWndProc)
        SetWindowLongPtrW(renderer::g_hwnd, GWLP_WNDPROC, (LONG_PTR)oWndProc);
    renderer::Shutdown();
}
}