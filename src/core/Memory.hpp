#pragma once
#include <Windows.h>
#include <cstdint>
#include <cstring>

class Memory {
public:
    uintptr_t client = 0;
    uintptr_t engine = 0;

    template <typename T> static T Read(uintptr_t a) {
        return a ? *reinterpret_cast<T*>(a) : T{};
    }
    template <typename T> static void Write(uintptr_t a, const T& v) {
        if (a) *reinterpret_cast<T*>(a) = v;
    }
    static void ReadRaw(uintptr_t a, void* o, size_t n) {
        if (a) std::memcpy(o, reinterpret_cast<const void*>(a), n);
    }
    static void WriteRaw(uintptr_t a, const void* in, size_t n) {
        if (!a) return;
        DWORD old; VirtualProtect((LPVOID)a, n, PAGE_EXECUTE_READWRITE, &old);
        std::memcpy(reinterpret_cast<void*>(a), in, n);
        VirtualProtect((LPVOID)a, n, old, &old);
    }
};

extern Memory mem;