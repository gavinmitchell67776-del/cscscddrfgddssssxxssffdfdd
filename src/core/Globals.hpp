#pragma once
#include "Memory.hpp"

namespace cfg {
    inline bool  esp_enabled      = true;
    inline bool  aim_enabled      = true;
    inline float aim_fov          = 100.0f;
    inline float aim_smooth       = 4.0f;
    inline bool  trigger_enabled  = false;
    inline bool  bhop_enabled     = true;
    inline bool  norecoil_enabled = false;
    inline bool  skinchanger_on   = true;
    inline bool  menu_open        = true;
    inline bool  unloading        = false;
    inline bool  debug_mode       = true;        // NEW: debug stats
    inline int   screen_w         = 1920;
    inline int   screen_h         = 1080;
    inline int   debug_enemies    = 0;           // NEW: enemy count
    inline int   debug_shots      = 0;           // NEW: shots fired
}