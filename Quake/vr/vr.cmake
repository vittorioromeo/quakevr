# vr.cmake -- adds the Quake VR module to the ironwail target (included from the top-level CMakeLists.txt).

# The module is C++23 and any of its files may include Zancle (external/zancle/README.md), which is written against the
# GCC/Clang builtins: GCC or Clang, on Windows clang-cl (e.g. Visual Studio's generator with -T ClangCL), not MSVC's cl.
if (MSVC AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
	message(FATAL_ERROR "Quake VR builds with clang-cl on Windows, not MSVC's cl (Zancle, Quake/vr/external/zancle, needs it): configure with -T ClangCL (or -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl)")
endif()
# GCC fails part-way through the build, minutes in: it rejects Zancle's __decay builtin in function signatures
# (vr_jobs.hpp) and instantiates a defaulted za::Pair::operator== eagerly (vr_motion.cpp) (docs/vr-port/LINUX.md).
# Stop here instead. QVR_ALLOW_GCC=ON tries anyway (a newer GCC, or a Zancle that builds with it).
option(QVR_ALLOW_GCC "Build with GCC anyway (it fails on Zancle: use clang)" OFF)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND NOT QVR_ALLOW_GCC)
	message(FATAL_ERROR "Quake VR builds with clang, not GCC (Zancle, Quake/vr/external/zancle, needs it). Use the preset (cmake --preset linux-release), or configure a new build folder with -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ (docs/vr-port/LINUX.md). -DQVR_ALLOW_GCC=ON tries GCC anyway.")
endif()

file(GLOB QVR_SRC CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_LIST_DIR}/*.cpp"
	"${CMAKE_CURRENT_LIST_DIR}/*.hpp"
	"${CMAKE_CURRENT_LIST_DIR}/*.h")

target_sources(ironwail PRIVATE ${QVR_SRC})
target_include_directories(ironwail PRIVATE
	"${CMAKE_CURRENT_LIST_DIR}/.."
	"${CMAKE_CURRENT_LIST_DIR}"
	"${CMAKE_CURRENT_LIST_DIR}/external"
	"${CMAKE_CURRENT_LIST_DIR}/external/zancle/include")
target_compile_definitions(ironwail PRIVATE ZA_STATIC)
# The version (vr_crash.cpp, VR_Version): the repository's VERSION file; a dev build (docs/vr-port/RELEASING.md).
file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/../../VERSION" QVR_VERSION LIMIT_COUNT 1)
string(STRIP "${QVR_VERSION}" QVR_VERSION)
target_compile_definitions(ironwail PRIVATE "QVR_VERSION=\"${QVR_VERSION}\"")
# A release build's code (the PC's make_release.ps1 /p:QvrReleaseVersion; the Quest's release APK, Android/build_native.sh
# with QVR_ANDROID_RELEASE=1): QVR_RELEASE (the tuning constants folded in, no live tuning, no checked sound reads), and
# the version without "-dev" (qvr_buildinfo.cmake: QVR_VERSION_DEV 0). docs/vr-port/ANDROID_RELEASE.md.
option(QVR_RELEASE "A release build's code: QVR_RELEASE, the version without -dev (OFF: a development build)" OFF)
if (QVR_RELEASE)
	target_compile_definitions(ironwail PRIVATE QVR_RELEASE)
endif()
# Linker (Linux): mold, then LLD, else the default linker; the link is most of a one-file rebuild (7-8 s of 11 with GNU ld).
# QVR_LINKER=default|lld|mold forces one; a missing one (or the auto probe failing, e.g. a Flatpak SDK without them)
# falls back to the default linker, so the build never depends on them.
set(QVR_LINKER "auto" CACHE STRING "Linux linker: auto (mold, then lld, else the default), default, lld or mold")
set_property(CACHE QVR_LINKER PROPERTY STRINGS auto default lld mold)
if (UNIX AND NOT APPLE AND NOT CMAKE_VERSION VERSION_LESS 3.18 AND NOT QVR_LINKER STREQUAL "default")
	include(CheckLinkerFlag)
	set(QVR_LINKER_USED "")
	foreach (qvr_ld mold lld)
		if (QVR_LINKER STREQUAL "auto" OR QVR_LINKER STREQUAL qvr_ld)
			check_linker_flag(CXX "-fuse-ld=${qvr_ld}" QVR_HAVE_LD_${qvr_ld})
			if (QVR_HAVE_LD_${qvr_ld})
				set(QVR_LINKER_USED ${qvr_ld})
				break()
			elseif (NOT QVR_LINKER STREQUAL "auto")
				message(WARNING "Quake VR: QVR_LINKER=${qvr_ld} but the compiler cannot link with it; using the default linker")
			endif()
		endif()
	endforeach()
	if (QVR_LINKER_USED)
		target_link_options(ironwail PRIVATE "-fuse-ld=${QVR_LINKER_USED}")
	endif()
	message(STATUS "Quake VR: linker ${QVR_LINKER_USED}")
endif()
# The build number and date (qvr_buildinfo.cmake: qvr_buildver.h, rewritten only when its text changes, before every build).
set(QVR_GEN_DIR "${CMAKE_BINARY_DIR}/qvr_gen")
add_custom_target(qvr_buildinfo ALL
	COMMAND "${CMAKE_COMMAND}" "-DQVR_REPO=${CMAKE_CURRENT_LIST_DIR}/../.." "-DQVR_OUT=${QVR_GEN_DIR}/qvr_buildver.h"
		"-DQVR_RELEASE=${QVR_RELEASE}"
		-P "${CMAKE_CURRENT_LIST_DIR}/qvr_buildinfo.cmake"
	BYPRODUCTS "${QVR_GEN_DIR}/qvr_buildver.h"
	COMMENT "Quake VR build number"
	VERBATIM)
add_dependencies(ironwail qvr_buildinfo)
target_include_directories(ironwail PRIVATE "${QVR_GEN_DIR}")
# OpenXR: the vendored Windows loader (the WGL binding); on Linux the system's loader and headers (pkg-config openxr:
# Arch's openxr, Debian's libopenxr-dev and libopenxr-loader1) and the GLX (Xlib) binding (docs/vr-port/LINUX.md).
# Without them (or QVR_OPENXR OFF) the Linux build has the mock backend alone.
option(QVR_OPENXR "Linux: the OpenXR backend (needs the OpenXR loader, pkg-config openxr, and X11/GLX)" ON)
if (UNIX AND NOT APPLE AND QVR_OPENXR)
	find_package(PkgConfig)
	if (PKG_CONFIG_FOUND)
		pkg_check_modules(QVR_OPENXR_PC IMPORTED_TARGET openxr)
	endif()
	find_package(X11)
	if (QVR_OPENXR_PC_FOUND AND X11_FOUND)
		target_link_libraries(ironwail PRIVATE PkgConfig::QVR_OPENXR_PC ${X11_LIBRARIES})
		target_include_directories(ironwail PRIVATE ${X11_INCLUDE_DIR})
		target_compile_definitions(ironwail PRIVATE QVR_HAVE_OPENXR)
		if (TARGET OpenGL::GLX)
			target_link_libraries(ironwail PRIVATE OpenGL::GLX)
		endif()
		message(STATUS "Quake VR: OpenXR backend on (loader ${QVR_OPENXR_PC_VERSION}, GLX binding)")
	else()
		message(STATUS "Quake VR: OpenXR backend off (no pkg-config openxr or X11): the mock backend alone")
	endif()
elseif (WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8)
	set(QVR_OPENXR_DIR "${CMAKE_CURRENT_LIST_DIR}/../../Windows/OpenXR")
	target_include_directories(ironwail PRIVATE "${QVR_OPENXR_DIR}/include")
	target_link_libraries(ironwail PRIVATE "${QVR_OPENXR_DIR}/lib/x64/openxr_loader.lib")
	target_compile_definitions(ironwail PRIVATE QVR_HAVE_OPENXR)
	add_custom_command(TARGET ironwail POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${QVR_OPENXR_DIR}/lib/x64/openxr_loader.dll" $<TARGET_FILE_DIR:ironwail>)
endif()

# No exceptions (docs/vr-port/CODE_STYLE.md): the module and Zancle are built without them (clang-cl /EHs-c-, after
# CMake's /EHsc: the later wins; elsewhere -fno-exceptions).
set_target_properties(ironwail PROPERTIES
	CXX_STANDARD 23
	CXX_STANDARD_REQUIRED ON
	CXX_EXTENSIONS OFF)
# clang-cl: C++23 itself (CMake asks for it with /std:c++latest, C++26 in clang-cl), on the C++ files alone (Visual
# Studio's generators give a target's $<COMPILE_LANGUAGE:CXX> options to its C files too).
if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
	set(QVR_CPP_SRC ${QVR_SRC})
	list(FILTER QVR_CPP_SRC INCLUDE REGEX "\\.cpp$")
	set_source_files_properties(${QVR_CPP_SRC} PROPERTIES COMPILE_OPTIONS "/clang:-std=c++23;/EHs-c-")
else()
	target_compile_options(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>")
endif()
# The precompiled header (vr_pch.hpp: the libraries and engine headers nearly every VR file includes), forced into the
# target's C++ files (the VR module's; the engine is C). -DQVR_PCH=OFF builds without it: a file that uses a header it
# doesn't include fails there (Misc/quakevr/check_nopch.sh).
option(QVR_PCH "Quake VR: the VR module's precompiled header (Quake/vr/vr_pch.hpp)" ON)
if (QVR_PCH AND NOT CMAKE_VERSION VERSION_LESS 3.16)
	target_precompile_headers(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_LIST_DIR}/vr_pch.hpp>")
endif()
# The menu (vr_menu.cpp and its page groups, vr_menu_pages_*.cpp): only what is marked inline is inlined (clang-cl /Ob1,
# clang -finline-hint-functions, gcc -fno-inline-functions). Its thousands of page builders and helpers were the
# inliner's work and the build's long pole; it is UI code (quakevr.props, the same).
file(GLOB QVR_MENU_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/vr_menu.cpp" "${CMAKE_CURRENT_LIST_DIR}/vr_menu_pages_*.cpp")
if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "/Ob1")
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "-finline-hint-functions")
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "-fno-inline-functions")
endif()
# They don't use the precompiled header: it is built with the usual inlining, and clang refuses a PCH whose inlining
# differs ("Inlining differs in precompiled file").
set_source_files_properties(${QVR_MENU_SRC} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# The C++ QuakeC (docs/vr-port/QC_TO_CPP.md; the Visual Studio build's /p:QvrQcCpp=1): -DQVR_QC_CPP=ON compiles the
# generated files in <repo>/build/qccpp (qc_sources.txt's list), which the Windows build with QVR_QC_CPP=1 writes from
# the same compile as the progs.dat they run (the Quest's: QVR_QC_CPP=1 Android/build_native.sh). vr_qc_cpp 1 runs
# them; the binding checks the loaded progs.dat is theirs. (Android adds -ffp-contract=off to every file: android.cmake.)
# The default on Android (the Quest's build: the files and the built-in image from the PC build, no progs.dat on the
# headset); OFF on Linux until step 3 commits the generated C++ as source (QC_TO_CPP.md section 9: the flatpak's
# FTEQCC has no -cppout), so Linux stays the interpreter build with progs.dat.
if (ANDROID)
	set(QVR_QC_CPP_DEFAULT ON)
else()
	set(QVR_QC_CPP_DEFAULT OFF)
endif()
option(QVR_QC_CPP "Quake VR: link the C++ QuakeC generated into build/qccpp (FTEQCC -cppout)" ${QVR_QC_CPP_DEFAULT})
set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/vr_qccpp.cpp" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
if (QVR_QC_CPP)
	set(QVR_QCCPP_DIR "${CMAKE_CURRENT_LIST_DIR}/../../build/qccpp")
	if (NOT EXISTS "${QVR_QCCPP_DIR}/qc_sources.txt")
		message(FATAL_ERROR "QVR_QC_CPP: no ${QVR_QCCPP_DIR}/qc_sources.txt (build the PC engine with QVR_QC_CPP=1 first)")
	endif()
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${QVR_QCCPP_DIR}/qc_sources.txt")
	# QVR_QC_CPP_UNITY (ON): the unity files the PC build joined them into (build/qccpp/qcu_NN.cpp, qcu_sources.txt;
	# ironwail.vcxproj QvrQcCppUnity, 32 by default; docs/vr-port/BUILD_SPEED.md), 32 large compiles instead of ~820.
	# Used only when qcu_sources.txt is at least as new as qc_sources.txt (a PC build with /p:QvrQcCppUnity=0 after the
	# last unity one leaves the unity files stale): else the files one by one, as with OFF.
	option(QVR_QC_CPP_UNITY "Quake VR: compile the C++ QuakeC as the PC build's unity files (qcu_sources.txt)" ON)
	set(QVR_QCCPP_LIST "qc_sources.txt")
	if (QVR_QC_CPP_UNITY AND EXISTS "${QVR_QCCPP_DIR}/qcu_sources.txt"
			AND "${QVR_QCCPP_DIR}/qcu_sources.txt" IS_NEWER_THAN "${QVR_QCCPP_DIR}/qc_sources.txt")
		set(QVR_QCCPP_LIST "qcu_sources.txt")
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${QVR_QCCPP_DIR}/qcu_sources.txt")
	endif()
	message(STATUS "QVR_QC_CPP: the C++ QuakeC from build/qccpp/${QVR_QCCPP_LIST}")
	file(STRINGS "${QVR_QCCPP_DIR}/${QVR_QCCPP_LIST}" QVR_QCCPP_NAMES)
	list(TRANSFORM QVR_QCCPP_NAMES PREPEND "${QVR_QCCPP_DIR}/")
	if (NOT EXISTS "${QVR_QCCPP_DIR}/qc_image.cpp")
		message(FATAL_ERROR "QVR_QC_CPP: no ${QVR_QCCPP_DIR}/qc_image.cpp (the built-in progs image: build the PC engine first)")
	endif()
	list(APPEND QVR_QCCPP_NAMES "${QVR_QCCPP_DIR}/qc_image.cpp") # (the built-in progs image: vr_qc_builtin_progs)
	target_sources(ironwail PRIVATE ${QVR_QCCPP_NAMES})
	target_include_directories(ironwail PRIVATE "${CMAKE_CURRENT_LIST_DIR}/qccpp")
	set_source_files_properties(${QVR_QCCPP_NAMES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
	# The generated code reads and writes the VM's memory as both floats and ints (a field stored as bits, then
	# compared as a float: the VM's own loads and stores): no type-based alias analysis, as clang-cl's default on the
	# PC. (Android's clang assumed an int store could not change a float field: the melee history index read stale
	# after its increment, ArrayGet*mh_hfar out of bounds on the Quest, qcconv2.)
	if (NOT MSVC)
		set_source_files_properties(${QVR_QCCPP_NAMES} PROPERTIES COMPILE_OPTIONS "-fno-strict-aliasing")
	endif()
	set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/vr_qccpp.cpp" PROPERTIES COMPILE_DEFINITIONS QVR_QC_CPP)
endif()

# Dear ImGui v1.92.8 (Quake/thirdparty/imgui, MIT: its LICENSE.txt): the flat-screen tools' UI (vr_imgui.cpp, the Rig
# Studio), the core and the SDL2 and OpenGL3 backends, a static library of its own (its own warnings, no precompiled
# header). The VR files include it as "thirdparty/imgui/imgui.h" (the Quake folder is on their path).
file(GLOB QVR_IMGUI_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../thirdparty/imgui/*.cpp")
add_library(qvr_imgui STATIC ${QVR_IMGUI_SRC})
target_include_directories(qvr_imgui PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../thirdparty/imgui")
target_link_libraries(qvr_imgui PRIVATE SDL2::SDL2 ${CMAKE_DL_LIBS})
set_target_properties(qvr_imgui PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_link_libraries(ironwail PRIVATE qvr_imgui)

# Box3D (external/box3d/README.md): the rigid-body physics library (vr_box3d.cpp), C17, run on the engine's job pool.
# No FMA contraction on gcc and clang: Box3D's cross-platform determinism relies on it.
# wide8.c holds its AVX2 kernels, used only on a CPU that has AVX2 (src/simd.c, run-time detection; wide4.c is the
# SSE2 copy): gcc and clang compile them for AVX2 by a pragma (src/core.h B3_AVX2_BEGIN), MSVC's cl needs /arch:AVX2 on
# that file alone (as upstream's CMake). clang-cl gets intrin.h first: verstable.h includes it inside that pragma, where
# clang refuses its declarations ("attribute 'target' multiversioning").
file(GLOB QVR_BOX3D_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/external/box3d/src/*.c")
add_library(qvr_box3d STATIC ${QVR_BOX3D_SRC})
target_include_directories(qvr_box3d PUBLIC "${CMAKE_CURRENT_LIST_DIR}/external/box3d/include")
set_target_properties(qvr_box3d PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON C_EXTENSIONS ON)
set(QVR_BOX3D_WIDE8 "${CMAKE_CURRENT_LIST_DIR}/external/box3d/src/wide8.c")
if (CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" AND CMAKE_C_COMPILER_ID STREQUAL "Clang")
	target_compile_options(qvr_box3d PRIVATE /clang:-ffp-contract=off)
	set_source_files_properties(${QVR_BOX3D_WIDE8} PROPERTIES COMPILE_OPTIONS "/FIintrin.h")
elseif (MSVC)
	if (CMAKE_C_COMPILER_ARCHITECTURE_ID MATCHES "^(x64|X86)$")
		set_source_files_properties(${QVR_BOX3D_WIDE8} PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
	endif()
elseif (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
	target_compile_options(qvr_box3d PRIVATE -ffp-contract=off)
endif()
if (UNIX AND NOT APPLE)
	target_link_libraries(qvr_box3d PUBLIC m)
endif()
target_link_libraries(ironwail PRIVATE qvr_box3d)

# Recast/Detour (external/recastnavigation/README.md): the navmesh library (vr_nav.cpp), a static library of Recast and
# Detour only, always optimised without its asserts (NDEBUG), Debug too; warnings off (vendored code).
file(GLOB QVR_RECAST_SRC CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_LIST_DIR}/external/recastnavigation/Recast/Source/*.cpp"
	"${CMAKE_CURRENT_LIST_DIR}/external/recastnavigation/Detour/Source/*.cpp")
add_library(qvr_recast STATIC ${QVR_RECAST_SRC})
target_include_directories(qvr_recast PUBLIC
	"${CMAKE_CURRENT_LIST_DIR}/external/recastnavigation/Recast/Include"
	"${CMAKE_CURRENT_LIST_DIR}/external/recastnavigation/Detour/Include")
target_compile_definitions(qvr_recast PRIVATE NDEBUG)
if (MSVC)
	target_compile_options(qvr_recast PRIVATE /O2 /Ob2 /RTC- /w)
else()
	target_compile_options(qvr_recast PRIVATE -O2 -w)
endif()
target_link_libraries(ironwail PRIVATE qvr_recast)

# Opus and RNNoise (external/opus/README.md, external/rnnoise/README.md): voice chat's codec (float, no DNN, no SIMD)
# and noise suppressor (its built-in model, plain C), static libraries always optimised (NDEBUG), Debug too; warnings off
# (vendored code). Plain C on every platform: the same objects on x64 and the Quest's arm64.
set(QVR_OPUS_DIR "${CMAKE_CURRENT_LIST_DIR}/external/opus")
file(GLOB QVR_OPUS_SRC CONFIGURE_DEPENDS "${QVR_OPUS_DIR}/src/*.c" "${QVR_OPUS_DIR}/celt/*.c" "${QVR_OPUS_DIR}/silk/*.c"
	"${QVR_OPUS_DIR}/silk/float/*.c")
add_library(qvr_opus STATIC ${QVR_OPUS_SRC})
target_include_directories(qvr_opus PUBLIC "${QVR_OPUS_DIR}/include")
target_include_directories(qvr_opus PRIVATE "${QVR_OPUS_DIR}/src" "${QVR_OPUS_DIR}/celt" "${QVR_OPUS_DIR}/silk"
	"${QVR_OPUS_DIR}/silk/float")
target_compile_definitions(qvr_opus PRIVATE NDEBUG OPUS_BUILD USE_ALLOCA HAVE_LRINT HAVE_LRINTF)
if (NOT WIN32)
	target_compile_definitions(qvr_opus PRIVATE HAVE_ALLOCA_H)
endif()
set(QVR_RNNOISE_DIR "${CMAKE_CURRENT_LIST_DIR}/external/rnnoise")
file(GLOB QVR_RNNOISE_SRC CONFIGURE_DEPENDS "${QVR_RNNOISE_DIR}/src/*.c")
add_library(qvr_rnnoise STATIC ${QVR_RNNOISE_SRC})
target_include_directories(qvr_rnnoise PUBLIC "${QVR_RNNOISE_DIR}/include")
# (its os_support.h, absent from its release, is Opus's: opus/celt after its own folders)
target_include_directories(qvr_rnnoise PRIVATE "${QVR_RNNOISE_DIR}/src" "${QVR_OPUS_DIR}/celt" "${QVR_OPUS_DIR}/include")
target_compile_definitions(qvr_rnnoise PRIVATE NDEBUG)
foreach(lib qvr_opus qvr_rnnoise)
	if (MSVC)
		target_compile_options(${lib} PRIVATE /O2 /Ob2 /RTC- /w)
	else()
		target_compile_options(${lib} PRIVATE -O2 -w)
	endif()
	if (NOT WIN32)
		target_link_libraries(${lib} PUBLIC m)
	endif()
endforeach()
target_link_libraries(ironwail PRIVATE qvr_opus qvr_rnnoise)

# stb_vorbis (external/stb_vorbis/README.md): the Ogg Vorbis music decoder of a build without libvorbisfile (the
# Quest's: snd_vorbis.c, VORBIS_USE_STB from the top-level CMakeLists.txt); a build with it has stb_vorbis too, for the
# fake-Android mode (-fakeandroid, QVR_STB_VORBIS). One C file, always optimised, warnings off (vendored code).
add_library(qvr_stb_vorbis STATIC "${CMAKE_CURRENT_LIST_DIR}/external/stb_vorbis/stb_vorbis.c")
if (MSVC)
	target_compile_options(qvr_stb_vorbis PRIVATE /O2 /Ob2 /RTC- /w)
else()
	target_compile_options(qvr_stb_vorbis PRIVATE -O2 -w)
	target_link_libraries(qvr_stb_vorbis PUBLIC m)
endif()
target_link_libraries(ironwail PRIVATE qvr_stb_vorbis)
target_compile_definitions(ironwail PRIVATE QVR_STB_VORBIS)

# Zancle (external/zancle/README.md): the modules the Quake VR code uses, a static library with its own settings: C++23;
# optimised and without Zancle's asserts (NDEBUG) in Release; in Debug by QVR_ZANCLE_DEBUG: ON, built as the engine's
# Debug with its asserts on (a failure calls vr_zancle.cpp's handler, installed by za::setAssertHandler, as in the
# engine's own files); OFF, as in Release (the engine's Debug then defines the assert function the library has not).
option(QVR_ZANCLE_DEBUG "Zancle's library in Debug: unoptimised, with its asserts (OFF: optimised, asserts off)" ON)
file(GLOB_RECURSE QVR_ZANCLE_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/external/zancle/src/*.cpp")
add_library(qvr_zancle STATIC ${QVR_ZANCLE_SRC})
target_include_directories(qvr_zancle PRIVATE
	"${CMAKE_CURRENT_LIST_DIR}/external/zancle/include"
	"${CMAKE_CURRENT_LIST_DIR}/external/zancle/src"
	"${CMAKE_CURRENT_LIST_DIR}/external/zancle/extlibs/moodycamel")
set_target_properties(qvr_zancle PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
if (QVR_ZANCLE_DEBUG)
	# Debug: the engine's own flags, and the asserts (their handler: vr_zancle.cpp); other configurations optimised.
	# QVR_ZANCLE_DEBUG tells the engine's vr_zancle.cpp that the library has its own assert function.
	set(QVR_ZANCLE_OPTIMISED "$<NOT:$<CONFIG:Debug>>")
	target_compile_definitions(qvr_zancle PRIVATE ZA_STATIC "$<${QVR_ZANCLE_OPTIMISED}:NDEBUG>")
	target_compile_definitions(ironwail PRIVATE "$<$<CONFIG:Debug>:QVR_ZANCLE_DEBUG>")
else()
	set(QVR_ZANCLE_OPTIMISED 1)
	target_compile_definitions(qvr_zancle PRIVATE NDEBUG ZA_STATIC)
endif()
if (MSVC)
	target_compile_options(qvr_zancle PRIVATE "$<${QVR_ZANCLE_OPTIMISED}:/O2;/Ob2;/RTC->" "/clang:-std=c++23" "/EHs-c-")
else()
	target_compile_options(qvr_zancle PRIVATE "$<${QVR_ZANCLE_OPTIMISED}:-O2>" -fno-exceptions)
endif()
find_package(Threads REQUIRED)
target_link_libraries(qvr_zancle PUBLIC Threads::Threads)
if (WIN32)
	target_link_libraries(qvr_zancle PUBLIC synchronization winmm)
endif()
target_link_libraries(ironwail PRIVATE qvr_zancle)

# mimalloc (external/mimalloc/README.md): the process's C heap, malloc/free and new/delete (vr_crtheap.c; new/delete
# call malloc/free, vr_alloccount.cpp). One C file, src/static.c, includes the others: its own target, qvr_mimalloc, so
# a change to ironwail's settings leaves it alone (docs/vr-port/archive/ROUND22.md, "Build speed, round 3"), with the settings
# it had as one of ironwail's files (the configuration's NDEBUG/DEBUG, _WIN32 on Windows). An OBJECT library: its object
# is linked into the executable itself, not taken from an archive (its definitions must win over the C library's).
# Windows (clang-cl, the DLL C runtime): vr_crtheap.c defines malloc and the rest and their import pointers (__imp_*), on
# 64-bit only. Elsewhere: mimalloc's own override (MI_MALLOC_OVERRIDE: malloc and the rest defined in the executable,
# which the shared libraries' calls bind to as well); not on macOS (its static override does not take there).
# OFF: the C library's heap, untouched; at run time on Windows -nomimalloc or QVR_MIMALLOC=0 does the same.
if (APPLE OR (WIN32 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8))
	set(QVR_MIMALLOC_DEFAULT OFF)
else()
	set(QVR_MIMALLOC_DEFAULT ON)
endif()
option(QVR_MIMALLOC "mimalloc as the process's heap (malloc/free, new/delete)" ${QVR_MIMALLOC_DEFAULT})
set(QVR_CRTHEAP_SRC "${CMAKE_CURRENT_LIST_DIR}/vr_crtheap.c" "${CMAKE_CURRENT_LIST_DIR}/vr_crtheap_info.c")
target_sources(ironwail PRIVATE ${QVR_CRTHEAP_SRC})
set_source_files_properties(${QVR_CRTHEAP_SRC} PROPERTIES INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/external/mimalloc/include")
if (QVR_MIMALLOC)
	add_library(qvr_mimalloc OBJECT "${CMAKE_CURRENT_LIST_DIR}/external/mimalloc/src/static.c")
	target_include_directories(qvr_mimalloc PRIVATE "${CMAKE_CURRENT_LIST_DIR}/external/mimalloc/include")
	target_compile_definitions(qvr_mimalloc PRIVATE $<$<CONFIG:Debug>:DEBUG=1> $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>)
	if (WIN32)
		target_compile_definitions(qvr_mimalloc PRIVATE _CRT_SECURE_NO_WARNINGS _WIN32)
	endif()
	target_link_libraries(ironwail PRIVATE qvr_mimalloc)
	set_source_files_properties(${QVR_CRTHEAP_SRC} PROPERTIES COMPILE_DEFINITIONS QVR_MIMALLOC)
	if (CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
		set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/vr_crtheap.c" PROPERTIES COMPILE_OPTIONS "/clang:-fno-builtin")
	else()
		# gcc/clang: mimalloc's override also defines the C++ operators, by their mangled names (alloc-override.c),
		# which collide with vr_alloccount.cpp's (counted, then malloc: mimalloc's all the same): renamed away here.
		set(QVR_MI_CXX_OPS _Znwm _Znam _Znwj _Znaj _ZdlPv _ZdaPv _ZdlPvm _ZdaPvm)
		foreach(op _Znwm _Znam _Znwj _Znaj)
			list(APPEND QVR_MI_CXX_OPS ${op}RKSt9nothrow_t ${op}St11align_val_t ${op}St11align_val_tRKSt9nothrow_t)
		endforeach()
		foreach(op _ZdlPv _ZdaPv)
			list(APPEND QVR_MI_CXX_OPS ${op}RKSt9nothrow_t ${op}St11align_val_t ${op}St11align_val_tRKSt9nothrow_t ${op}mSt11align_val_t)
		endforeach()
		list(TRANSFORM QVR_MI_CXX_OPS REPLACE "^(.+)$" "\\1=qvr_mimalloc_unused\\1")
		target_compile_definitions(qvr_mimalloc PRIVATE MI_MALLOC_OVERRIDE ${QVR_MI_CXX_OPS})
		target_compile_options(qvr_mimalloc PRIVATE -fno-builtin-malloc -fno-builtin-free -fno-builtin-calloc -fno-builtin-realloc)
	endif()
endif()
