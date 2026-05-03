#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <filesystem>
#include <string>

// Detect whether we were launched from Explorer (no parent terminal)
static bool LaunchedFromExplorer() {
    DWORD pids[2];
    DWORD count = GetConsoleProcessList(pids, 2);
    return count <= 1;   // we're the only one on this console = no parent shell
}

static DWORD FindPid(const wchar_t* exeName) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe{ sizeof(pe) };
    DWORD pid = 0;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (!_wcsicmp(pe.szExeFile, exeName)) { pid = pe.th32ProcessID; break; }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
}

static int Run(int argc, wchar_t** argv) {
    std::wstring dllPath;
    if (argc >= 2) {
        dllPath = argv[1];
    } else {
        // Default: <injector folder>\cs2cheat.dll  (works whether you copy
        // inject.exe alongside the dll, or run from build/Release)
        wchar_t exeDir[MAX_PATH];
        GetModuleFileNameW(nullptr, exeDir, MAX_PATH);
        std::filesystem::path p(exeDir);
        p.remove_filename();
        p /= L"cs2cheat.dll";
        dllPath = p.wstring();
    }

    if (!std::filesystem::exists(dllPath)) {
        std::wcerr << L"[X] DLL not found: " << dllPath << L"\n";
        return 1;
    }
    std::wcout << L"[*] DLL: " << dllPath << L"\n";

    std::wcout << L"[*] Looking for cs2.exe (waiting up to 5 min)...\n";
    DWORD pid = 0;
    for (int i = 0; i < 600 && !pid; ++i) {
        pid = FindPid(L"cs2.exe");
        if (!pid) Sleep(500);
    }
    if (!pid) { std::wcerr << L"[X] cs2.exe not running\n"; return 2; }
    std::wcout << L"[+] cs2.exe PID = " << pid << L"\n";

    HANDLE proc = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION
                              | PROCESS_VM_WRITE   | PROCESS_VM_READ
                              | PROCESS_QUERY_INFORMATION, FALSE, pid);
    if (!proc) {
        std::wcerr << L"[X] OpenProcess failed: " << GetLastError()
                   << L"  (try running as Administrator)\n";
        return 3;
    }

    int needed = WideCharToMultiByte(CP_ACP, 0, dllPath.c_str(), -1
                                        , nullptr, 0, nullptr, nullptr);
    std::string ansiPath(needed, '\0');
    WideCharToMultiByte(CP_ACP, 0, dllPath.c_str(), -1,
                        ansiPath.data(), needed, nullptr, nullptr);  
    ansiPath.resize(needed - 1);
    SIZE_T bytes = ansiPath.size() + 1;
    LPVOID remote = VirtualAllocEx(proc, nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote) { std::wcerr << L"[X] VirtualAllocEx failed\n"; CloseHandle(proc); return 4; }

    if (!WriteProcessMemory(proc, remote, ansiPath.c_str(), bytes, nullptr)) {
        std::wcerr << L"[X] WriteProcessMemory failed\n";
        VirtualFreeEx(proc, remote, 0, MEM_RELEASE);
        CloseHandle(proc); return 5;
    }

    HMODULE k32 = GetModuleHandleW(L"kernel32.dll");
    LPTHREAD_START_ROUTINE loadLib =
        (LPTHREAD_START_ROUTINE)GetProcAddress(k32, "LoadLibraryA");

    HANDLE thread = CreateRemoteThread(proc, nullptr, 0, loadLib, remote, 0, nullptr);
    if (!thread) {
        std::wcerr << L"[X] CreateRemoteThread failed: " << GetLastError() << L"\n";
        VirtualFreeEx(proc, remote, 0, MEM_RELEASE);
        CloseHandle(proc); return 6;
    }

    WaitForSingleObject(thread, INFINITE);
    DWORD exitCode = 0;
    GetExitCodeThread(thread, &exitCode);

    if (exitCode == 0) std::wcerr << L"[!] LoadLibraryA returned NULL — DLL failed to load\n";
    else               std::wcout << L"[+] DLL loaded at base 0x" << std::hex << exitCode << L"\n";

    VirtualFreeEx(proc, remote, 0, MEM_RELEASE);
    CloseHandle(thread);
    CloseHandle(proc);
    return exitCode == 0 ? 7 : 0;
}

int wmain(int argc, wchar_t** argv) {
    int rc = Run(argc, argv);
    if (LaunchedFromExplorer()) {
        std::wcout << L"\nPress any key to close...";
        std::cin.get();
    }
    return rc;
}