# android.cmake -- the Android (Quest standalone) build's settings, included by the top-level CMakeLists.txt when the
# NDK's toolchain is in use (ANDROID). docs/vr-port/QUEST_OPTIMISATIONS.md, C3; Android/README.md says how to build.
#
# The engine is a shared library (libquakevr.so) that SDL2's Java activity loads and calls (SDL_main); SDL2 is built
# from its source (QVR_SDL2_DIR: SDL2's source folder, 2.30.x) into libSDL2.so. Vulkan 1.1 through SDL's
# loader, the log through logcat (liblog), WAV and Ogg Vorbis music (stb_vorbis: CMakeLists.txt, vr.cmake), no
# curl; OpenXR through Khronos' Android loader (C4a, QVR_OPENXR_ANDROID_DIR).

if (NOT ANDROID)
	message(FATAL_ERROR "Android/android.cmake is for the NDK's toolchain (ANDROID)")
endif()
if (NOT CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND NOT ANDROID_ABI STREQUAL "arm64-v8a")
	message(WARNING "Quake VR: Android builds are arm64-v8a (the Quest); this one is ${ANDROID_ABI}${CMAKE_ANDROID_ARCH_ABI}")
endif()

# No floating-point contraction (FMA) anywhere: the NDK's clang contracts by default (-ffp-contract=on) and AArch64 has
# FMA, which would change results the PC build gets without it (the AO bake's reference bits, QuakeC physics, Box3D's
# determinism). Every target, SDL2's too (QUEST_OPTIMISATIONS.md section 2.2).
add_compile_options(-ffp-contract=off)

# The release APK (Android/build_native.sh with QVR_ANDROID_RELEASE=1; docs/vr-port/ANDROID_RELEASE.md): ThinLTO across
# the engine, its libraries and SDL2, as the PC's release (ReleaseLTO); the link's cache in the build folder makes a
# relink after a one-file change quick. vr_menu.cpp stays out (qvr_android_target: -Os, the menus' giant file).
option(QVR_ANDROID_LTO "ThinLTO (the release APK)" OFF)
if (QVR_ANDROID_LTO)
	add_compile_options(-flto=thin)
	add_link_options(-flto=thin "-Wl,--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto-cache")
	message(STATUS "Quake VR (Android): ThinLTO on")
endif()

# Profile-guided optimisation (docs/vr-port/ANDROID_RELEASE.md, "The profile"): the release is compiled with a count of
# what ran in the Quest's big fights (Android/quakevr.profdata, kept in the repository): the hot code inlined and laid
# out together, the cold out of its way. It changes no result (no fast maths, no contraction, as above). No file: a
# warning, a build without it; one older than the source: clang warns and leaves the changed functions without.
# QVR_ANDROID_PROFILE=generate in the environment: the counting build that makes a new one; =off: without; =<file>.
# The functions of one file are told from another's by the file's name alone, not its folder: any checkout can use it.
set(qvrProfile "$ENV{QVR_ANDROID_PROFILE}")
set(qvrProfileNames "SHELL:-mllvm -static-func-full-module-prefix=false")
if (qvrProfile STREQUAL "generate")
	add_compile_options(-fprofile-generate "${qvrProfileNames}")
	add_compile_definitions(QVR_PROFILE_GENERATE)
	add_link_options(-fprofile-generate)
	message(STATUS "Quake VR (Android): counting for a profile (vr_android_profile writes it)")
elseif (QVR_ANDROID_LTO AND NOT qvrProfile STREQUAL "off")
	if (qvrProfile STREQUAL "")
		set(qvrProfile "${CMAKE_CURRENT_LIST_DIR}/quakevr.profdata")
	endif()
	if (EXISTS "${qvrProfile}")
		file(SHA256 "${qvrProfile}" qvrProfileSum) # (in the command line: a new profile compiles everything again)
		add_compile_options("-fprofile-use=${qvrProfile}" "${qvrProfileNames}")
		add_compile_definitions(QVR_PROFILE_SUM=${qvrProfileSum})
		message(STATUS "Quake VR (Android): profile-guided (${qvrProfile})")
	else()
		message(WARNING "Quake VR (Android): no profile (${qvrProfile}): built without it, slower on the Quest")
	endif()
endif()

set(QVR_SDL2_DIR "$ENV{QVR_SDL2_DIR}" CACHE PATH "SDL2's source folder (2.30.x): built here as libSDL2.so")
if (NOT EXISTS "${QVR_SDL2_DIR}/CMakeLists.txt")
	message(FATAL_ERROR "Quake VR (Android): QVR_SDL2_DIR must name SDL2's source folder (got '${QVR_SDL2_DIR}')")
endif()
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_VULKAN ON CACHE BOOL "" FORCE)
set(SDL_OPENGL OFF CACHE BOOL "" FORCE)
set(SDL_OPENGLES OFF CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL2_DISABLE_SDL2MAIN ON CACHE BOOL "" FORCE)
set(SDL2_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
set(SDL2_DISABLE_UNINSTALL ON CACHE BOOL "" FORCE)
add_subdirectory("${QVR_SDL2_DIR}" sdl2 EXCLUDE_FROM_ALL)

# mimalloc stays off: overriding malloc from a library the app loads late is not what bionic expects (vr.cmake's
# QVR_MIMALLOC; C6 can measure it). No user directories ($HOME): the base folder is the app's external files folder.
set(QVR_MIMALLOC OFF CACHE BOOL "" FORCE)
set(ENABLE_USERDIRS FALSE CACHE STRING "" FORCE)
set(QVR_OPENXR OFF CACHE BOOL "" FORCE) # Use the NDK loader below instead of Linux's.

# OpenXR (C4): Khronos' loader for Android (its AAR, unpacked: jni/arm64-v8a/libopenxr_loader.so, which the APK
# carries), the engine's own OpenXR headers (Windows/OpenXR/include, newer than the loader's: the same API); the Vulkan
# binding and the loader's Android init (vr_backend_openxr*.cpp, __ANDROID__). Without the folder: the mock backend.
set(QVR_OPENXR_ANDROID_DIR "$ENV{QVR_OPENXR_ANDROID_DIR}" CACHE PATH
	"Khronos' OpenXR loader for Android, its AAR unpacked (jni/arm64-v8a/libopenxr_loader.so); empty: no OpenXR")
set(QVR_OPENXR_ANDROID_LOADER "${QVR_OPENXR_ANDROID_DIR}/jni/arm64-v8a/libopenxr_loader.so")
set(QVR_OPENXR_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/../Windows/OpenXR/include") # (here: the macro's is the caller's)

# ironwail's target is a shared library here (the top-level CMakeLists.txt); these are its Android settings.
macro(qvr_android_target)
	set_target_properties(ironwail PROPERTIES OUTPUT_NAME quakevr)
	target_link_libraries(ironwail PRIVATE android log)
	# A missing symbol fails the link, not the app's start (dlopen).
	target_link_options(ironwail PRIVATE "-Wl,--no-undefined")
	# (Not here: -Wl,-Bsymbolic with -fno-semantic-interposition -fno-plt, which bind the library's own calls and
	# globals inside it: PLT slots 7,330 -> 533, GOT data 6,066 -> 4, but no gain measured on the Quest 3, QuakeC
	# or CPU busy, in two interleaved APK pairs: QUEST_OPTIMISATIONS.md, "QuakeC's interpreter" (qcvm, 2026-11-28).)
	# The menus' giant file at -Os (C5g, QUEST_OPTIMISATIONS.md 6zr): the NDK's clang 18 took ~18 minutes on it at -O3 and more
	# than 10 at -O1, 17 seconds at -Os; menu code, nothing a frame waits on.
	# Not in ThinLTO either (QVR_ANDROID_LTO): its link-time optimisation would be the same slow pass.
	if (QVR_ANDROID_LTO)
		set_source_files_properties("${CMAKE_SOURCE_DIR}/Quake/vr/vr_menu.cpp" PROPERTIES COMPILE_OPTIONS "-Os;-fno-lto")
	else()
		set_source_files_properties("${CMAKE_SOURCE_DIR}/Quake/vr/vr_menu.cpp" PROPERTIES COMPILE_OPTIONS "-Os")
	endif()
	if (QVR_OPENXR_ANDROID_DIR AND EXISTS "${QVR_OPENXR_ANDROID_LOADER}")
		add_library(qvr_openxr_loader SHARED IMPORTED)
		set_target_properties(qvr_openxr_loader PROPERTIES IMPORTED_LOCATION "${QVR_OPENXR_ANDROID_LOADER}")
		target_link_libraries(ironwail PRIVATE qvr_openxr_loader)
		target_include_directories(ironwail PRIVATE "${QVR_OPENXR_INCLUDE}")
		target_compile_definitions(ironwail PRIVATE QVR_HAVE_OPENXR)
		# Beside libquakevr.so, for Android/package_apk.sh.
		add_custom_command(TARGET ironwail POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different "${QVR_OPENXR_ANDROID_LOADER}" $<TARGET_FILE_DIR:ironwail>)
		message(STATUS "Quake VR (Android): OpenXR backend on (${QVR_OPENXR_ANDROID_LOADER})")
	else()
		message(STATUS "Quake VR (Android): OpenXR backend off (QVR_OPENXR_ANDROID_DIR: no jni/arm64-v8a/libopenxr_loader.so): the mock backend alone")
	endif()
endmacro()
