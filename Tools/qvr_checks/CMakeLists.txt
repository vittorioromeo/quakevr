# qvr_checks -- the build's source checks (README.md): its own small CMake project, built Release with the game's
# Windows toolchain (Visual Studio's clang-cl, Ninja; Windows/cmake/clangcl-toolchain.cmake) into build/qvr_checks:
#   python Misc/quakevr/qvr_paths.py checks --build          (configures once, then builds only what changed)
# or by hand:
#   cmake -S Tools/qvr_checks -B build/qvr_checks -G Ninja -DCMAKE_BUILD_TYPE=Release
#         -DCMAKE_TOOLCHAIN_FILE=Windows/cmake/clangcl-toolchain.cmake && cmake --build build/qvr_checks
cmake_minimum_required(VERSION 3.21)
project(qvr_checks CXX)

if (NOT WIN32)
	message(FATAL_ERROR "qvr_checks is Windows-only (Win32 processes and file mapping)")
endif()
if (NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

get_filename_component(QVR_REPO "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(ZANCLE "${QVR_REPO}/Quake/vr/external/zancle")
add_executable(qvr_checks
	main.cpp common.cpp statics.cpp small_checks.cpp test_numbers.cpp test_verdicts.cpp canonical.cpp std_uses.cpp pose_sync.cpp pose_parity.cpp toolsync.cpp
	"${ZANCLE}/src/Zancle/Base/Abort.cpp" "${ZANCLE}/src/Zancle/Base/Assert.cpp" "${ZANCLE}/src/Zancle/Chrono/Clock.cpp"
	"${ZANCLE}/src/Zancle/Concurrency/Thread.cpp" "${ZANCLE}/src/Zancle/String/String.cpp")
target_include_directories(qvr_checks PRIVATE "${ZANCLE}/include" "${ZANCLE}/src")
target_compile_definitions(qvr_checks PRIVATE NDEBUG _CRT_SECURE_NO_WARNINGS ZA_STATIC)
# (as the old project: C++23, optimised, the static C runtime: the exe runs from anywhere)
target_compile_options(qvr_checks PRIVATE /clang:-std=c++23 /O2 /W4)
set_target_properties(qvr_checks PROPERTIES MSVC_RUNTIME_LIBRARY MultiThreaded RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_link_libraries(qvr_checks PRIVATE winmm)
