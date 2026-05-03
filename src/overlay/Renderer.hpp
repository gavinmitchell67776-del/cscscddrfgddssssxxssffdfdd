#pragma once
#include <d3d11.h>

namespace renderer {
    bool Init(IDXGISwapChain* sc);
    void Shutdown();
    void NewFrame();
    void EndFrame();

    extern ID3D11Device*           g_dev;
    extern ID3D11DeviceContext*    g_ctx;
    extern ID3D11RenderTargetView* g_rtv;
    extern HWND                    g_hwnd;
    extern bool                    g_ready;
}