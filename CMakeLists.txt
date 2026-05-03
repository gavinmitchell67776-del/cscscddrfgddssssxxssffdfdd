cmake_minimum_required(VERSION 3.20)
project(cs2cheat C CXX)              # ← C added here
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)

# ImGui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/deps/imgui)
add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)

# MinHook
set(MH_DIR ${CMAKE_SOURCE_DIR}/deps/minhook)
add_library(minhook STATIC
    ${MH_DIR}/src/buffer.c
    ${MH_DIR}/src/hook.c
    ${MH_DIR}/src/trampoline.c
    ${MH_DIR}/src/hde/hde64.c
)
target_include_directories(minhook PUBLIC ${MH_DIR}/include)

# Cheat DLL
file(GLOB_RECURSE SRC CONFIGURE_DEPENDS src/*.cpp src/*.hpp)
add_library(cs2cheat SHARED ${SRC})
set_target_properties(cs2cheat PROPERTIES OUTPUT_NAME "cs2cheat" SUFFIX ".dll")
target_include_directories(cs2cheat PRIVATE
    src src/core src/game src/features src/overlay src/overlay/ui src/data)
target_link_libraries(cs2cheat PRIVATE imgui minhook d3d11 dxgi d3dcompiler)

# Injector exe
add_executable(injector injector/Injector.cpp)
set_target_properties(injector PROPERTIES OUTPUT_NAME "inject")