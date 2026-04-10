cmake_minimum_required(VERSION 4.1)
project(iaudio)
# 使用静态 CRT
#set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_CXX_STANDARD 20)
find_package(RtAudio CONFIG REQUIRED)
find_package(SoundTouch CONFIG REQUIRED)
#find_package(SoundTouch CONFIG REQUIRED)
add_executable(iaudio main.cpp)
# 手动包含 SoundTouch 静态库头文件
#include_directories("E:/vcpkg/installed/x64-windows-static/include")
# SoundTouch 手动 include/lib
#include_directories("E:/vcpkg/installed/x64-windows/include")
#link_directories("E:/vcpkg/installed/x64-windows/debug/lib") # debug
#link_directories("E:/vcpkg/installed/x64-windows/lib")
# -DVCPKG_TARGET_TRIPLET=x64-windows-static
target_link_libraries(iaudio PRIVATE RtAudio::rtaudio)
target_link_libraries(iaudio PRIVATE SoundTouch::SoundTouch SoundTouch::SoundTouchDLL)
# 指定 Release 的 SoundTouchDLL.lib
#target_link_libraries(iaudio PRIVATE SoundTouch::SoundTouch)
# 手动 link 静态库
#target_link_libraries(iaudio PRIVATE
#        "E:/vcpkg/installed/x64-windows-static/debug/lib/SoundTouch.lib"
#)