cmake_minimum_required(VERSION 3.7)
include(${CMAKE_CURRENT_SOURCE_DIR}/Misc/cmake/ExtractVersion.cmake)
# QVR: Windows with clang-cl (CMakePresets.json: release, debug): the C runtime by CMAKE_MSVC_RUNTIME_LIBRARY, the debug
# information format by CMAKE_MSVC_DEBUG_INFORMATION_FORMAT (set below), not by the default flags.
foreach(qvr_policy CMP0091 CMP0141)
	if (POLICY ${qvr_policy})
		cmake_policy(SET ${qvr_policy} NEW)
	endif()
endforeach()
project(ironwail VERSION ${IRONWAIL_VERSION})

cmake_policy(SET CMP0072 NEW)   #OpenGL_GL_PREFERENCE to GLVND

# QVR: the Windows build (CMake + Ninja + clang-cl, Windows/cmake/clangcl-toolchain.cmake; docs/vr-port/BUILD_SPEED.md,
# "Building with CMake on Windows"; the presets in CMakePresets.json, their folders in Misc/quakevr/qvr_paths.py): Release
# optimised for speed (/O2 /Ob3 /Gw, string pooling, no security checks; no ThinLTO, QVR_LTO=ON for it), the static
# C runtime (the exe and its DLLs need no Visual C++ redistributable), debug information in the objects (/Z7) gathered into a .pdb by lld-link.
if (WIN32 AND CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" AND CMAKE_C_COMPILER_ID STREQUAL "Clang")
	set(QVR_WINCLANG ON)
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT Embedded)
	foreach(lang C CXX)
		set(CMAKE_${lang}_FLAGS_RELEASE "/O2 /Oi /Gy /GF /GS- /Ob3 /Gw /DNDEBUG")
		set(CMAKE_${lang}_FLAGS_DEBUG "/Od /Ob0 /RTC1")
	endforeach()
	foreach(kind EXE SHARED)
		set(CMAKE_${kind}_LINKER_FLAGS_RELEASE "/DEBUG /OPT:REF /OPT:ICF")
		set(CMAKE_${kind}_LINKER_FLAGS_DEBUG "/DEBUG")
	endforeach()
	# (QuakeVR.rc is Windows-1252: its copyright sign; rc.exe's default, llvm-rc's by /C)
	set(CMAKE_RC_FLAGS "${CMAKE_RC_FLAGS} /C 1252")
	# (every file: SDL_cpuinfo.h's <mm3dnow.h> left out; VS2026's clang has _m_prefetch built in, so
	# SDL_endian.h's own definition of it is skipped by its guard macro)
	add_compile_definitions(SDL_DISABLE_MM3DNOW_H)
	if (CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 20)
		add_compile_definitions(__PRFCHWINTRIN_H)
	endif()
	option(QVR_LTO "Windows: ThinLTO (presets release-lto, release-dist: releases and timings)" OFF)
	if (QVR_LTO)
		add_compile_options(-flto=thin)
		add_link_options("/lldltocache:${CMAKE_BINARY_DIR}/lto.cache" "/lldltocachepolicy:cache_size_bytes=1g")
	endif()
	# A compile cache (docs/vr-port/BUILD_SPEED.md, "ccache"): -DQVR_CCACHE=<ccache.exe> (the kit's build.sh) runs every
	# compile through it (CMake's compiler launcher). The objects then don't name the tree they were built in (the
	# compile folder "." in the debug information, no command line in the CodeView records, no time stamp: /Brepro), so
	# another worktree gets a byte-identical object from the cache (ccache's base_dir: the tree, CCACHE_BASEDIR). Off for
	# a Visual Studio build (the debugger then finds sources relative to the tree). Precompiled headers are not cached:
	# configure QVR_PCH=OFF with it.
	set(QVR_CCACHE "" CACHE FILEPATH "Windows: a compile cache's exe (ccache.exe) in front of clang-cl; empty: none")
	if (QVR_CCACHE)
		set(CMAKE_C_COMPILER_LAUNCHER "${QVR_CCACHE}")
		set(CMAKE_CXX_COMPILER_LAUNCHER "${QVR_CCACHE}")
		# Header dependencies by /showIncludes (Ninja deps=msvc), not CMake's clang-cl default of a .d file (-MD -MF): a
		# ccache hit does not write that file (it does not know the /clang:-prefixed -MF), so every cached object was
		# recorded with no header dependencies and an edit of a header or a unity member never rebuilt it (a renumbered
		# tunable kept its old table). ccache replays /showIncludes' output on a hit.
		foreach(lang C CXX)
			set(CMAKE_DEPFILE_FLAGS_${lang} "/showIncludes")
			set(CMAKE_${lang}_DEPFILE_FORMAT msvc)
		endforeach()
		add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/Brepro;/clang:-fdebug-compilation-dir=.;/clang:-gno-codeview-command-line>")
		message(STATUS "Quake VR: compile cache ${QVR_CCACHE}")
	endif()
else()
	set(QVR_WINCLANG OFF)
endif()

if (WIN32)
	list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/Windows/cmake-modules)
endif()

option(QVR_DEDICATED "Build the dedicated host without the interactive frame loop" OFF)
if (ANDROID AND QVR_DEDICATED)
	message(FATAL_ERROR "The dedicated host is a desktop executable")
endif()

if (ANDROID) # QVR: the Quest's build (Android/android.cmake: SDL2 from source, GLES, WAV and Ogg (stb_vorbis) music, no curl yet)
	include(${CMAKE_CURRENT_SOURCE_DIR}/Android/android.cmake)
else()
find_package(SDL2 REQUIRED)
if (NOT QVR_DEDICATED)
	find_package(OpenGL REQUIRED)
endif()
if (NOT QVR_WINCLANG) # QVR: the Windows build compiles its own (Quake/vr/vr.cmake, qvr_curl)
	find_package(CURL)
endif()

find_package(PkgConfig)
endif()

if (PKG_CONFIG_FOUND AND NOT ANDROID AND NOT QVR_DEDICATED)
    pkg_check_modules(PC_MPG123 IMPORTED_TARGET libmpg123)
    pkg_check_modules(PC_MAD IMPORTED_TARGET mad)
    pkg_check_modules(PC_OPUSFILE IMPORTED_TARGET opusfile)
    pkg_check_modules(PC_FLAC IMPORTED_TARGET flac)
    pkg_check_modules(PC_VORBISFILE IMPORTED_TARGET vorbisfile)
    pkg_check_modules(PC_TREMOR IMPORTED_TARGET vorbisidec)
    pkg_check_modules(PC_MIKMOD IMPORTED_TARGET libmikmod)
    pkg_check_modules(PC_MODPLUG IMPORTED_TARGET libmodplug)
    pkg_check_modules(PC_XMP IMPORTED_TARGET libxmp)
endif()

if (WIN32 AND NOT QVR_DEDICATED)
	if (QVR_WINCLANG) # QVR: the codecs linked in (static libraries: Quake/vr/codecs.cmake), before the DLLs' module
		include(Quake/vr/codecs.cmake)
	endif()
	find_package(BundledCODECS)
	if (QVR_WINCLANG) # QVR: the codecs the Windows build uses (mpg123, not libmad; libxmp, not MikMod or ModPlug;
		# stb_vorbis, not libvorbisfile or Tremor: Quake/vr/codecs.cmake)
		foreach(qvr_codec MAD MIKMOD MODPLUG VORBISFILE TREMOR)
			set(PC_${qvr_codec}_FOUND FALSE)
		endforeach()
	endif()
endif()

file(GLOB IWAIL_SRC CONFIGURE_DEPENDS "Quake/*.c" "Quake/*.h")

list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/lodepng.h)
list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/lodepng.c)

if (UNIX)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/pl_win.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_wipx.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_wipx.h)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_wins.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_wins.h)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_win.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_win.h)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/sys_sdl_win.c)
elseif (WIN32)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/pl_linux.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_bsd.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_bsd.h)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_udp.c)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/net_udp.h)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/sys_sdl_unix.c)
    # QVR: the manifest has its "ANSI" file functions read UTF-8, as the engine writes paths (folders with accented letters)
    list(APPEND IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Windows/QuakeVR.rc ${CMAKE_CURRENT_SOURCE_DIR}/Windows/QuakeVR.manifest)
endif()

if (PC_MPG123_FOUND)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/snd_mp3.c)
elseif (PC_MAD_FOUND)
    list(REMOVE_ITEM IWAIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/Quake/snd_mpg123.c)
endif()

include(Quake/vr/qvr_classify.cmake)
qvr_partition_engine("${CMAKE_CURRENT_SOURCE_DIR}/Quake/vr/engine_modules.txt" ${IWAIL_SRC})

if (ANDROID) # QVR: a library SDL2's Java activity loads (libquakevr.so)
	add_library(ironwail SHARED ${IWAIL_SRC})
	qvr_android_target()
else()
add_executable(ironwail ${IWAIL_SRC})
if (QVR_DEDICATED)
    set_target_properties(ironwail PROPERTIES OUTPUT_NAME qvr-dedicated)
    # Only the host and modules embedding interactive integration tests need distinct objects.
    qvr_source_define(QVR_DEDICATED Quake/main_sdl.c Quake/host.c
                      Quake/vr/vr_host_lifecycle.cpp Quake/vr/vr_climbrope.cpp)
endif()
endif()
include(Quake/vr/vr.cmake) # QVR
if (UNIX)
	target_link_libraries(ironwail PRIVATE m)
	set(ENABLE_USERDIRS TRUE CACHE STRING "Enable user directories")
elseif (WIN32)
	target_link_libraries(ironwail PRIVATE ws2_32 Winmm)
	if (MINGW)
		#When the GNU linker is used together with SDL2_Main,
		#it is very particular about the library ordering
		#on the link command line
		target_link_libraries(ironwail PRIVATE mingw32)
		if (SDL2_MAIN_LIBRARY)
			target_link_libraries(ironwail PRIVATE SDL2::main)
		endif()
	endif()
endif()
target_link_libraries(ironwail PRIVATE SDL2::SDL2)

if (CURL_FOUND)
	target_link_libraries(ironwail PRIVATE CURL::libcurl)
else()
	target_compile_definitions(ironwail PRIVATE WITHOUT_CURL)
endif()

if (ANDROID OR QVR_DEDICATED)
	# (GLES and EGL: Android/android.cmake; dedicated links no renderer or OpenGL)
elseif (OpenGL::OpenGL)
	target_link_libraries(ironwail PRIVATE OpenGL::OpenGL)
else()
	target_link_libraries(ironwail PRIVATE OpenGL::GL)
endif()

target_compile_definitions(ironwail PRIVATE $<$<CONFIG:Debug>:DEBUG=1> $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1> USE_SDL2 USE_CODEC_WAVE)
if (MSVC)
	target_compile_definitions(ironwail PRIVATE _CRT_SECURE_NO_WARNINGS _WIN32)
endif()
if (QVR_WINCLANG) # QVR: the engine's own (its warnings as errors, C17)
	target_compile_definitions(ironwail PRIVATE _USE_WINSOCK2 _CRT_NONSTDC_NO_DEPRECATE _WINSOCK_DEPRECATED_NO_WARNINGS)
	target_compile_options(ironwail PRIVATE /W3 /WX)
	set_target_properties(ironwail PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON WIN32_EXECUTABLE ON)
	# (the debugger's views of the engine's types, Windows/ironwail.natvis: kept in the .pdb)
	target_link_options(ironwail PRIVATE "/NATVIS:${CMAKE_CURRENT_SOURCE_DIR}/Windows/ironwail.natvis")
endif()

if (ENABLE_USERDIRS)
	target_compile_definitions(ironwail PRIVATE DO_USERDIRS=1)
endif()

if (NOT QVR_DEDICATED)
if (QVR_CODEC_INCLUDES) # QVR: the linked-in codecs' headers ahead of Windows/codecs/include's (Quake/vr/codecs.cmake)
	target_include_directories(ironwail BEFORE PRIVATE ${QVR_CODEC_INCLUDES})
endif()
if (PC_MPG123_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_MP3)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_MPG123)
elseif (PC_MAD_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_MP3)
	target_link_libraries(ironwail PUBLIC PkgConfig::PC_MAD)
endif()

if (PC_OPUSFILE_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_OPUS)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_OPUSFILE)
endif()

if (PC_FLAC_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_FLAC)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_FLAC)
endif()

if (PC_VORBISFILE_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_VORBIS)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_VORBISFILE)
elseif (PC_TREMOR_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_VORBIS VORBIS_USE_TREMOR)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_TREMOR)
else() # QVR: no libvorbisfile (the Quest's Android build): stb_vorbis (Quake/vr/vr.cmake, qvr_stb_vorbis)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_VORBIS VORBIS_USE_STB)
endif()

if (PC_MIKMOD_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_MIKMOD)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_MIKMOD)
endif()

if (PC_MODPLUG_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_MODPLUG)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_MODPLUG)
endif()

if (PC_XMP_FOUND)
	target_compile_definitions(ironwail PRIVATE USE_CODEC_XMP)
    target_link_libraries(ironwail PUBLIC PkgConfig::PC_XMP)
endif()

if (PC_MIKMOD_FOUND OR PC_MODPLUG_FOUND OR PC_XMP_FOUND)
    target_compile_definitions(ironwail PRIVATE USE_CODEC_UMX)
endif()
endif() # optional playback codecs

if (QVR_WINCLANG)
	# QVR: the run-time DLLs next to the exe (codecs, SDL2, Steam Audio; OpenXR's loader: vr.cmake) and the
	# engine's ironwail.pak (the release package ships it beside the exe): only those that changed, when the exe is linked.
	file(GLOB QVR_RUNTIME_DLLS "${CMAKE_CURRENT_SOURCE_DIR}/Windows/SDL2/lib64/*.dll")
	list(APPEND QVR_RUNTIME_DLLS "${CMAKE_CURRENT_SOURCE_DIR}/Quake/ironwail.pak")
	if (NOT QVR_DEDICATED)
		file(GLOB QVR_CODEC_DLLS "${CMAKE_CURRENT_SOURCE_DIR}/Windows/codecs/x64/*.dll")
		# (the exe uses neither, above: only Makefile.w64's options could. package-quakevr.ps1 lists the DLLs that ship)
		list(FILTER QVR_CODEC_DLLS EXCLUDE REGEX "/lib(mad|mikmod)-[0-9]+\\.dll$")
		foreach(qvr_gone ${QVR_CODEC_DLLS_GONE}) # (linked in now: Quake/vr/codecs.cmake)
			list(FILTER QVR_CODEC_DLLS EXCLUDE REGEX "/${qvr_gone}$")
		endforeach()
		list(APPEND QVR_RUNTIME_DLLS ${QVR_CODEC_DLLS} "${CMAKE_CURRENT_SOURCE_DIR}/Quake/vr/external/steamaudio/lib/windows-x64/phonon.dll")
		# NVIDIA's DLSS runtime for development runs (docs/vr-port/TEMPORAL.md: NGX finds nvngx_dlss.dll, and the frame
		# generation's nvngx_dlssg.dll, next to the exe): the DLSS SDK's x64 release DLLs, when a copy of the SDK is on this
		# machine (QVR_DLSS_SDK: the cache or the environment; else C:/OHWorkspace/tools/DLSS, the 310.9.16 tag). Never
		# shipped: Windows/package-quakevr.ps1 leaves nvngx_* out (Setup's optional "NVIDIA DLSS" component downloads it).
		if (NOT QVR_DLSS_SDK AND DEFINED ENV{QVR_DLSS_SDK})
			set(QVR_DLSS_SDK "$ENV{QVR_DLSS_SDK}")
		endif()
		if (NOT QVR_DLSS_SDK AND EXISTS "C:/OHWorkspace/tools/DLSS/lib/Windows_x86_64/rel")
			set(QVR_DLSS_SDK "C:/OHWorkspace/tools/DLSS")
		endif()
		set(QVR_DLSS_SDK "${QVR_DLSS_SDK}" CACHE PATH "The NVIDIA DLSS SDK (its lib/Windows_x86_64/rel DLLs are copied beside the exe for development runs; empty: none)")
		file(GLOB QVR_DLSS_RUNTIME "${QVR_DLSS_SDK}/lib/Windows_x86_64/rel/nvngx_dlss*.dll")
		if (QVR_DLSS_SDK AND QVR_DLSS_RUNTIME)
			list(APPEND QVR_RUNTIME_DLLS ${QVR_DLSS_RUNTIME})
			message(STATUS "Quake VR: DLSS runtime from ${QVR_DLSS_SDK} (development runs only; never packaged)")
		else()
			message(STATUS "Quake VR: no DLSS SDK (QVR_DLSS_SDK): DLSS needs nvngx_dlss.dll beside the exe")
		endif()
	endif()
	add_custom_command(TARGET ironwail POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${QVR_RUNTIME_DLLS} $<TARGET_FILE_DIR:ironwail>
		VERBATIM)
elseif (WIN32)
	#Copy DLL dependencies to output folder
	add_custom_command(TARGET ironwail POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:ironwail> $<TARGET_FILE_DIR:ironwail>
		COMMAND_EXPAND_LISTS)

	#VORBISFILE and OPUSFILE both use the libogg-0.dll
	if (OGG_DLL AND (PC_VORBISFILE_FOUND OR PC_OPUSFILE_FOUND) AND NOT "libogg-0.dll" IN_LIST QVR_CODEC_DLLS_GONE) # QVR: (codecs.cmake's)
		add_custom_command(TARGET ironwail POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different ${OGG_DLL} $<TARGET_FILE_DIR:ironwail>
			COMMAND_EXPAND_LISTS)
	endif()
	#libvorbisfile depends on libvorbis-0.dll
	if (PC_VORBISFILE_FOUND AND VORBIS_DLL AND NOT "libvorbis-0.dll" IN_LIST QVR_CODEC_DLLS_GONE) # QVR: (codecs.cmake's)
		add_custom_command(TARGET ironwail POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VORBIS_DLL} $<TARGET_FILE_DIR:ironwail>
			COMMAND_EXPAND_LISTS)
	endif()
	#libopusfile depends on libopus-0.dll
	if (PC_OPUSFILE_FOUND AND OPUS_DLL AND NOT "libopus-0.dll" IN_LIST QVR_CODEC_DLLS_GONE) # QVR: (codecs.cmake's)
		add_custom_command(TARGET ironwail POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different ${OPUS_DLL} $<TARGET_FILE_DIR:ironwail>
			COMMAND_EXPAND_LISTS)
	endif()
	#CURL wants libz.dll
	if (CURL_FOUND AND ZLIB_DLL)
		add_custom_command(TARGET ironwail POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ZLIB_DLL} $<TARGET_FILE_DIR:ironwail>
				COMMAND_EXPAND_LISTS)
	endif()
endif()

