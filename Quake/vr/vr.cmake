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

target_include_directories(ironwail PRIVATE
	"${CMAKE_CURRENT_LIST_DIR}/.."
	"${CMAKE_CURRENT_LIST_DIR}"
	"${CMAKE_CURRENT_LIST_DIR}/external"
	"${CMAKE_CURRENT_LIST_DIR}/external/zancle/include")
target_compile_definitions(ironwail PRIVATE ZA_STATIC)
# The version (vr_crash.cpp, VR_Version): the repository's VERSION file; a dev build (docs/vr-port/RELEASING.md).
file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/../../VERSION" QVR_VERSION LIMIT_COUNT 1)
string(STRIP "${QVR_VERSION}" QVR_VERSION)
# A changed VERSION reconfigures: the command line's QVR_VERSION must match qvr_buildver.h's (regenerated every build),
# or every includer of both fails with -Wmacro-redefined (beta8: a configured tree's first build after the bump).
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../../VERSION")
target_compile_definitions(ironwail PRIVATE "QVR_VERSION=\"${QVR_VERSION}\"")
# A release build's code (the PC's preset release-dist; the Linux packages, Misc/linux/flatpak/build.sh; the Quest's
# release APK, Android/build_native.sh with QVR_ANDROID_RELEASE=1): QVR_RELEASE (the tuning constants folded in, no live tuning, no checked sound reads), and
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
		"-DQVR_RELEASE=${QVR_RELEASE}" "-DQVR_FULL=${QVR_WINCLANG}" "-DQVR_CONFIG=${CMAKE_BUILD_TYPE}" "-DQVR_LTO=${QVR_LTO}"
		-P "${CMAKE_CURRENT_LIST_DIR}/qvr_buildinfo.cmake"
	BYPRODUCTS "${QVR_GEN_DIR}/qvr_buildver.h"
	COMMENT "Quake VR build number"
	VERBATIM)
add_dependencies(ironwail qvr_buildinfo)
target_include_directories(ironwail PRIVATE "${QVR_GEN_DIR}")
# The Vulkan binding has no native window dependency.
option(QVR_OPENXR "Linux: the OpenXR backend (needs pkg-config openxr)" ON)
if (UNIX AND NOT APPLE AND QVR_OPENXR AND NOT QVR_DEDICATED)
	find_package(PkgConfig)
	if (PKG_CONFIG_FOUND)
		pkg_check_modules(QVR_OPENXR_PC IMPORTED_TARGET openxr)
	endif()
	if (QVR_OPENXR_PC_FOUND)
		target_link_libraries(ironwail PRIVATE PkgConfig::QVR_OPENXR_PC)
		target_compile_definitions(ironwail PRIVATE QVR_HAVE_OPENXR)
		message(STATUS "Quake VR: OpenXR backend on (loader ${QVR_OPENXR_PC_VERSION}, Vulkan binding)")
	else()
		message(STATUS "Quake VR: OpenXR backend off (no pkg-config openxr): the mock backend alone")
	endif()
elseif (WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT QVR_DEDICATED)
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
	# (Ninja: the target's own C++ options, which the precompiled header's compile, cmake_pch.cxx, shares; Visual
	# Studio's generators: on each file, as source options, which also keep the files out of the unity groups)
	if (CMAKE_GENERATOR MATCHES "Visual Studio")
		set(QVR_CPP_SRC ${QVR_SRC})
		list(FILTER QVR_CPP_SRC INCLUDE REGEX "\\.cpp$")
		set_source_files_properties(${QVR_CPP_SRC} PROPERTIES COMPILE_OPTIONS "/clang:-std=c++23;/EHs-c-")
	else()
		target_compile_options(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/clang:-std=c++23;/EHs-c->")
	endif()
else()
	target_compile_options(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>")
endif()
# The VR object targets each precompile the libraries with their own side definitions.
# -DQVR_PCH=OFF builds without it: a file that uses a header it
# doesn't include fails there (Misc/quakevr/check_nopch.sh).
option(QVR_PCH "Quake VR: the VR module's precompiled header (Quake/vr/vr_pch.hpp)" ON)
if (QVR_PCH AND NOT CMAKE_VERSION VERSION_LESS 3.16)
	# Windows: the engine's C files too, quakedef.h's (forced in before a file's own includes), except miniz, strlcat
	# and strlcpy.
	if (QVR_WINCLANG)
		target_precompile_headers(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:C>:${CMAKE_CURRENT_LIST_DIR}/../quakedef.h>")
		foreach(f miniz.c strlcat.c strlcpy.c)
			set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/../${f}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
		endforeach()
	endif()
endif()
# The menu (vr_menu.cpp and its page groups, vr_menu_pages_*.cpp): only what is marked inline is inlined (clang-cl /Ob1,
# clang -finline-hint-functions, gcc -fno-inline-functions). Its thousands of page builders and helpers were the
# inliner's work and the build's long pole; it is UI code.
file(GLOB QVR_MENU_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/vr_menu.cpp" "${CMAKE_CURRENT_LIST_DIR}/vr_menu_pages_*.cpp")
if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "/Ob1")
	if (QVR_WINCLANG) # (outside Debug also at -O1: its backend 4.1 -> 3.3 s alone, bs3engine)
		set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "$<$<NOT:$<CONFIG:Debug>>:/clang:-O1>")
	endif()
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "-finline-hint-functions")
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	set_property(SOURCE ${QVR_MENU_SRC} APPEND PROPERTY COMPILE_OPTIONS "-fno-inline-functions")
endif()
# They don't use the precompiled header: it is built with the usual inlining, and clang refuses a PCH whose inlining
# differs ("Inlining differs in precompiled file").
set_source_files_properties(${QVR_MENU_SRC} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# The game code (Quake/game: the C++ converted from QuakeC at the source switch, docs/vr-port/QC_TO_CPP.md), on every
# platform, with the built-in progs image (game_table.cpp, game_defs.cpp: no progs.dat is read or shipped). -DQVR_NO_TESTS=ON: its
# release flavour (the tests not built in), as the packages ship it (Android/build_native.sh's release, the flatpak).
option(QVR_NO_TESTS "Quake VR: the game code's release flavour (the tests not built in)" OFF)
set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/vr_qccpp.cpp" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
get_filename_component(QVR_GAME_DIR "${CMAKE_CURRENT_LIST_DIR}/../game" ABSOLUTE)
file(GLOB_RECURSE QVR_GAME_SRC CONFIGURE_DEPENDS "${QVR_GAME_DIR}/*.cpp")
target_include_directories(ironwail PRIVATE "${CMAKE_CURRENT_LIST_DIR}/../game")
# Each game file's view of the globals (gview/<file>.h: the ones it names, the functions' and fields' numbers and the settings;
# and the engine's definitions of the globals and fields, *.inc; docs/vr-port/BUILD_SPEED.md, "globsplit"), made by Misc/quakevr/game_gview.py before the game compiles. All are outputs of the step: a view rewritten during a build
# rebuilds its file in that build, one whose text stays rebuilds nothing.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(QVR_GAME_VIEWS "${CMAKE_BINARY_DIR}/gameviews")
set(QVR_DERIVED "${QVR_GAME_VIEWS}/vr")
set(QVR_TOOLS "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr")
# Name every header for Ninja. A default edit only rewrites its own area's
# header. Crossing an area threshold can change the set of outputs.
set(QVR_SETTING_INPUTS "${CMAKE_CURRENT_LIST_DIR}/vr_cvars.inc"
    "${CMAKE_CURRENT_LIST_DIR}/vr_tunables.inc" "${CMAKE_CURRENT_LIST_DIR}/vr_agholds.inc"
    "${QVR_TOOLS}/includes/generated_files.py")
foreach(kind cvar tunable)
    set(generator "${QVR_TOOLS}/includes/gen_${kind}_areas.py")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${QVR_SETTING_INPUTS} "${generator}")
    execute_process(COMMAND "${Python3_EXECUTABLE}" "${generator}" --outputs
        RESULT_VARIABLE status OUTPUT_VARIABLE names OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT status EQUAL 0 OR NOT names)
        message(FATAL_ERROR "Cannot enumerate ${kind} area headers")
    endif()
    set(outputs "")
    foreach(name IN LISTS names)
        list(APPEND outputs "${QVR_DERIVED}/${kind}s/${name}")
    endforeach()
    add_custom_command(OUTPUT "${QVR_GAME_VIEWS}/${kind}.stamp"
        COMMAND "${Python3_EXECUTABLE}" "${generator}" --out "${QVR_DERIVED}/${kind}s"
        COMMAND "${CMAKE_COMMAND}" -E touch "${QVR_GAME_VIEWS}/${kind}.stamp"
        DEPENDS "${generator}" ${QVR_SETTING_INPUTS}
        BYPRODUCTS ${outputs} VERBATIM)
endforeach()
file(GLOB QVR_GAME_DECLS CONFIGURE_DEPENDS "${QVR_GAME_DIR}/decls/*.h")
set(QVR_GV_SCRIPT "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/game_gview.py")
add_custom_command(OUTPUT "${QVR_GAME_VIEWS}/frames.stamp"
    COMMAND "${Python3_EXECUTABLE}" "${QVR_TOOLS}/game_frames.py" --out "${QVR_DERIVED}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${QVR_GAME_VIEWS}/frames.stamp"
    DEPENDS ${QVR_GAME_SRC} ${QVR_GAME_DECLS} "${QVR_GAME_DIR}/game_globals.h" "${QVR_GAME_DIR}/game_fields.h"
        "${QVR_GAME_DIR}/game_texts.h" "${QVR_GV_SCRIPT}" "${QVR_TOOLS}/game_src.py"
        "${QVR_TOOLS}/game_frames.py" "${QVR_TOOLS}/includes/generated_files.py"
    BYPRODUCTS "${QVR_DERIVED}/vr_mdl_frames.inc" VERBATIM)
set(QVR_GV_OUT "${QVR_GAME_VIEWS}/game_globaldefs.inc" "${QVR_GAME_VIEWS}/game_fielddefs.inc" "${QVR_GAME_VIEWS}/game_fieldofs.inc"
	"${QVR_GAME_VIEWS}/game_framerows.inc")
foreach(f ${QVR_GAME_SRC})
	file(RELATIVE_PATH r "${QVR_GAME_DIR}" "${f}")
	if (NOT r STREQUAL "game_gview_check.cpp")
		string(REGEX REPLACE "[.]cpp$" ".h" r "${r}")
		list(APPEND QVR_GV_OUT "${QVR_GAME_VIEWS}/gview/${r}")
	endif()
endforeach()
add_custom_command(OUTPUT "${QVR_GAME_VIEWS}/views.stamp"
	COMMAND "${Python3_EXECUTABLE}" "${QVR_GV_SCRIPT}" --out "${QVR_GAME_VIEWS}"
	COMMAND "${CMAKE_COMMAND}" -E touch "${QVR_GAME_VIEWS}/views.stamp"
	DEPENDS ${QVR_GAME_SRC} ${QVR_GAME_DECLS} "${QVR_GAME_DIR}/game_globals.h" "${QVR_GAME_DIR}/game_fields.h" "${QVR_GV_SCRIPT}"
		"${CMAKE_CURRENT_LIST_DIR}/vr_cvars.inc" "${CMAKE_CURRENT_LIST_DIR}/vr_agholds.inc" "${CMAKE_CURRENT_LIST_DIR}/vr_tunables.inc"
		"${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/includes/gen_cvar_areas.py" "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/includes/gen_tunable_areas.py"
	BYPRODUCTS ${QVR_GV_OUT}
	COMMENT "Quake VR game views of the globals"
	VERBATIM)
add_custom_target(qvr_game_views DEPENDS "${QVR_GAME_VIEWS}/views.stamp" "${QVR_GAME_VIEWS}/cvar.stamp"
    "${QVR_GAME_VIEWS}/tunable.stamp" "${QVR_GAME_VIEWS}/frames.stamp")
add_dependencies(ironwail qvr_game_views)
target_include_directories(ironwail PRIVATE "${QVR_GAME_VIEWS}" "${QVR_DERIVED}")
# Unity groups (Windows: on, 8 files a group; QVR_GAME_UNITY=0: one file a compile, the
# default elsewhere; docs/vr-port/BUILD_SPEED.md, "Unity groups for the game code"): Misc/quakevr/game_unity.py joins the
# game files into ${CMAKE_BINARY_DIR}/gameunity/gu_<a member>.cpp (it is given the files relative to the
# repository root). The members stay in the target as headers (the IDE lists them), the group
# files and the files left on their own are compiled. Before every build that changed a game file (or game_unity.py) the
# groups are written again (a group file only when its text changes); when the set of groups changes, the build stops
# once ("QVR-GAMEUNITY: ... build again") and the next one configures anew with the new groups.
if (QVR_WINCLANG)
	set(QVR_GAME_UNITY_DEFAULT 8)
else()
	set(QVR_GAME_UNITY_DEFAULT 0)
endif()
set(QVR_GAME_UNITY ${QVR_GAME_UNITY_DEFAULT} CACHE STRING "Quake VR: the game code's unity groups, N files a group (0: one file a compile)")
option(QVR_GAME_TESTS_O0 "Quake VR: the unity groups of the tests (*_test.cpp) compile their own code unoptimised" ON)
set(QVR_GAME_COMPILED ${QVR_GAME_SRC})
if (QVR_GAME_UNITY GREATER 0)
	find_package(Python3 REQUIRED COMPONENTS Interpreter)
	set(QVR_GU_DIR "${CMAKE_BINARY_DIR}/gameunity")
	set(QVR_GU_BASE "${CMAKE_CURRENT_LIST_DIR}/../..") # (the items' base: the repository's root)
	get_filename_component(QVR_GU_BASE "${QVR_GU_BASE}" ABSOLUTE)
	set(QVR_GU_ITEMS "")
	foreach(f ${QVR_GAME_SRC})
		file(RELATIVE_PATH r "${QVR_GU_BASE}" "${f}")
		string(REPLACE "/" "\\" r "${r}")
		string(APPEND QVR_GU_ITEMS "${r}\n")
	endforeach()
	file(MAKE_DIRECTORY "${QVR_GU_DIR}")
	file(CONFIGURE OUTPUT "${QVR_GU_DIR}/items.txt" CONTENT "${QVR_GU_ITEMS}" @ONLY)
	set(QVR_GU_SCRIPT "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/game_unity.py")
	set(QVR_GU_ARGS "${QVR_GAME_UNITY}" "${QVR_GU_DIR}/items.txt" "${QVR_GU_DIR}" "${QVR_GU_DIR}/reps.txt" "${QVR_GU_DIR}/solo.txt")
	if (QVR_GAME_TESTS_O0)
		list(APPEND QVR_GU_ARGS --tests-o0)
	endif()
	execute_process(COMMAND "${Python3_EXECUTABLE}" "${QVR_GU_SCRIPT}" ${QVR_GU_ARGS} WORKING_DIRECTORY "${QVR_GU_BASE}"
		RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE out)
	if (NOT rc EQUAL 0)
		message(FATAL_ERROR "game_unity.py failed: ${out}")
	endif()
	string(STRIP "${out}" out)
	message(STATUS "Quake VR: ${out}")
	# (the groups this configuration builds: the build-time step compares its own against these)
	file(READ "${QVR_GU_DIR}/reps.txt" QVR_GU_REPS_TEXT)
	file(READ "${QVR_GU_DIR}/solo.txt" QVR_GU_SOLO_TEXT)
	file(CONFIGURE OUTPUT "${QVR_GU_DIR}/configured.txt" CONTENT "${QVR_GU_REPS_TEXT}--\n${QVR_GU_SOLO_TEXT}" @ONLY)
	set(QVR_GU_FILES "")
	file(STRINGS "${QVR_GU_DIR}/reps.txt" QVR_GU_REPS)
	foreach(rep ${QVR_GU_REPS})
		get_filename_component(name "${rep}" NAME_WE)
		list(APPEND QVR_GU_FILES "${QVR_GU_DIR}/gu_${name}.cpp")
	endforeach()
	set(QVR_GU_SOLO "")
	file(STRINGS "${QVR_GU_DIR}/solo.txt" QVR_GU_SOLO_ITEMS)
	foreach(it ${QVR_GU_SOLO_ITEMS})
		string(REPLACE "\\" "/" it "${it}")
		get_filename_component(it "${QVR_GU_BASE}/${it}" ABSOLUTE)
		list(APPEND QVR_GU_SOLO "${it}")
	endforeach()
	set(QVR_GU_MEMBERS ${QVR_GAME_SRC})
	list(REMOVE_ITEM QVR_GU_MEMBERS ${QVR_GU_SOLO})
	set_source_files_properties(${QVR_GU_MEMBERS} PROPERTIES HEADER_FILE_ONLY ON)
	set(QVR_GAME_COMPILED ${QVR_GU_FILES} ${QVR_GU_SOLO})
	# A changed set of groups makes the next build configure again (this file is one of the configuration's inputs).
	set(QVR_GU_RECONF "${QVR_GU_DIR}/reconfigure.stamp")
	if (NOT EXISTS "${QVR_GU_RECONF}")
		file(WRITE "${QVR_GU_RECONF}" "")
	endif()
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${QVR_GU_RECONF}" "${QVR_GU_SCRIPT}")
	file(GLOB_RECURSE QVR_GAME_HDR CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../game/*.h")
	add_custom_command(OUTPUT "${QVR_GU_DIR}/groups.stamp"
		COMMAND "${CMAKE_COMMAND}" "-DPYTHON=${Python3_EXECUTABLE}" "-DSCRIPT=${QVR_GU_SCRIPT}" "-DBASE=${QVR_GU_BASE}"
			"-DDIR=${QVR_GU_DIR}" "-DARGS=${QVR_GU_ARGS}" -P "${CMAKE_CURRENT_LIST_DIR}/qvr_game_unity.cmake"
		DEPENDS ${QVR_GAME_SRC} ${QVR_GAME_HDR} "${QVR_GU_SCRIPT}" "${QVR_GU_DIR}/items.txt" "${CMAKE_CURRENT_LIST_DIR}/qvr_game_unity.cmake"
		BYPRODUCTS ${QVR_GU_FILES}
		COMMENT "Quake VR game unity groups"
		VERBATIM)
	add_custom_target(qvr_game_unity DEPENDS "${QVR_GU_DIR}/groups.stamp")
	add_dependencies(ironwail qvr_game_unity)
	target_sources(ironwail PRIVATE ${QVR_GU_MEMBERS})
endif()
target_sources(ironwail PRIVATE ${QVR_GAME_COMPILED})
set_source_files_properties(${QVR_GAME_COMPILED} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
if (QVR_NO_TESTS)
	# Use one definition across all C++ consumers and their PCH. A source
	# definition here would take every VR file out of unity builds.
	target_compile_definitions(ironwail PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:QVR_NO_TESTS>")
	message(STATUS "Quake VR: the game code's release flavour (QVR_NO_TESTS: the tests not built in)")
endif()
# Every actual game compilation is server-side, including generated gu_*.cpp and the
# standalone files. Append after QVR_NO_TESTS so neither definition replaces the other.
set_property(SOURCE ${QVR_GAME_COMPILED} APPEND PROPERTY COMPILE_DEFINITIONS QVR_SERVER_TU)

# game_unity.py packs *_test.cpp files separately and names each generated
# source gu_<representative>.cpp, so this matches both forms of the same TU.
# Even no-tests groups hoist their headers; the declarations themselves
# are elided by vr_view_probes.hpp when tests are disabled.
foreach(f IN LISTS QVR_GAME_COMPILED)
	if (f MATCHES "_test[.]cpp$")
		set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_DEFINITIONS QVR_GAME_TEST_TU)
		if (QVR_DEDICATED)
			set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_DEFINITIONS QVR_DEDICATED)
		endif()
	endif()
endforeach()

# VR translation units compile in a side-specific target, including unity and PCH builds.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_LIST_DIR}/modules.txt")
qvr_classify("${CMAKE_CURRENT_LIST_DIR}/modules.txt" ${QVR_SRC} ${QVR_GAME_SRC})
# The Vulkan core's C++ (Quake/vk: vk_ngx.cpp): the client's, as its C files (qvr_partition_engine).
file(GLOB QVR_VK_CPP CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../vk/*.cpp")
list(APPEND QVR_CLIENT_SRC ${QVR_VK_CPP})
# Only view-driven test modules may request render observations from the client.
if(QVR_INTERACTIVE_TEST_SRC)
    qvr_source_define(QVR_INTERACTIVE_TEST_TU ${QVR_INTERACTIVE_TEST_SRC})
endif()
list(REMOVE_ITEM QVR_SRC ${QVR_CLIENT_SRC} ${QVR_SERVER_SRC} ${QVR_SHARED_SRC} ${QVR_EXCLUDED_SRC})
foreach(f IN LISTS QVR_SRC)
    if(NOT f MATCHES "[.](h|hpp)$")
        message(FATAL_ERROR "VR source outside classified targets: ${f}")
    endif()
endforeach()
target_sources(ironwail PRIVATE ${QVR_SRC})

function(qvr_add_objects bucket side lang)
	add_library(${bucket} OBJECT ${ARGN})
	# Generator expressions include options and usage requirements added
	# later in the parent CMakeLists, without linking the executable back.
	foreach(prop COMPILE_DEFINITIONS COMPILE_OPTIONS INCLUDE_DIRECTORIES)
		set_property(TARGET ${bucket} PROPERTY ${prop} "$<TARGET_PROPERTY:ironwail,${prop}>")
	endforeach()
	# Keep imported targets' SYSTEM paths on the object compilations too.
	# ironwail consumes TARGET_OBJECTS, so this adds no second link step.
	target_link_libraries(${bucket} PRIVATE "$<TARGET_PROPERTY:ironwail,LINK_LIBRARIES>")
	target_compile_definitions(${bucket} PRIVATE QVR_${side}_TU)
	if (ANDROID)
		set_target_properties(${bucket} PROPERTIES POSITION_INDEPENDENT_CODE ON)
	endif()
	if (lang STREQUAL "CXX")
		set_target_properties(${bucket} PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
		if (QVR_PCH AND NOT CMAKE_VERSION VERSION_LESS 3.16)
			target_precompile_headers(${bucket} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/vr_pch.hpp")
		endif()
	else()
		# quakedef.h includes both sides, so only the mixed host may use its PCH.
		set_target_properties(${bucket} PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON)
	endif()
	add_dependencies(${bucket} qvr_buildinfo qvr_game_views)
	target_sources(ironwail PRIVATE $<TARGET_OBJECTS:${bucket}>)
endfunction()
if (QVR_DEDICATED)
	set(QVR_SIDES SERVER SHARED)
else()
	set(QVR_SIDES CLIENT SERVER SHARED)
endif()
foreach(side IN LISTS QVR_SIDES)
	string(TOLOWER "${side}" suffix)
	qvr_add_objects(qvr_${suffix} ${side} CXX ${QVR_${side}_SRC})
	qvr_add_objects(qvr_engine_${suffix} ${side} C ${QVR_ENGINE_${side}_SRC})
endforeach()

# The Vulkan port (docs/vr-port/vulkan/DESIGN.md, 11). Quake/vk's files compile on their own: file-local
# names as short as `state` and `images`, and nobody else sees the Vulkan headers.
if (NOT QVR_DEDICATED)
	file(GLOB QVR_VK_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../vk/*.c" "${CMAKE_CURRENT_LIST_DIR}/../vk/*.cpp")
	set_source_files_properties(${QVR_VK_SRC} PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
	# The shader pack (Misc/quakevr/vulkan/pack.py: its head): shaders.qvkpack, qvk_programs.h and qvk_pack_data.h in the
	# build's qvr_shaders, on the include path; a file whose content stays isn't written. It is made before anything that may
	# include them compiles, whenever a file of Quake/shaders, a vk/ header or the tool has changed. It needs glslc or glslangValidator.
	set(QVR_VK_PACK "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/vulkan/pack.py")
	set(QVR_VK_SHADERS "${CMAKE_BINARY_DIR}/qvr_shaders")
	file(MAKE_DIRECTORY "${QVR_VK_SHADERS}")
	# A machine without a shader compiler takes a finished pack of the same platform: by itself the one that this tree's Windows
	# build has made (WSL: build that first).
	set(QVR_VK_PACK_FROM "" CACHE PATH "Quake VR: a folder with a finished shader pack (pack.py's --out), for a machine without a shader compiler")
	set(from "${QVR_VK_PACK_FROM}")
	if (NOT from AND NOT WIN32 AND NOT ANDROID AND "$ENV{VULKAN_SDK}" STREQUAL "" AND "$ENV{QVR_VULKAN_SDK}" STREQUAL "")
		find_program(QVR_GLSLC NAMES glslc glslangValidator)
		if (NOT QVR_GLSLC AND EXISTS "${CMAKE_CURRENT_LIST_DIR}/../../build/win-release/qvr_shaders/pack.stamp")
			set(from "${CMAKE_CURRENT_LIST_DIR}/../../build/win-release/qvr_shaders")
		endif()
	endif()
	if (from)
		message(STATUS "Quake VR: the shader pack is a finished one, from ${from}")
		foreach(f qvk_programs.h shaders.qvkpack)
			configure_file("${from}/${f}" "${QVR_VK_SHADERS}/${f}" COPYONLY) # (configures again when it changes)
		endforeach()
		# (qvk_pack_data.h names the pack where it was made)
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${from}/qvk_pack_data.h")
		file(READ "${from}/qvk_pack_data.h" text)
		string(REGEX REPLACE "QVK_PACK_FILE \"[^\"]*\"" "QVK_PACK_FILE \"${QVR_VK_SHADERS}/shaders.qvkpack\"" text "${text}")
		file(CONFIGURE OUTPUT "${QVR_VK_SHADERS}/qvk_pack_data.h" CONTENT "${text}" @ONLY)
	else()
		find_package(Python3 REQUIRED COMPONENTS Interpreter)
		set(QVR_VK_PLATFORM pc)
		set(QVR_VK_PACK_ARGS)
		if (QVR_RELEASE)
			list(APPEND QVR_VK_PACK_ARGS --no-tests)
		endif()
		if (ANDROID)
			set(QVR_VK_PLATFORM quest)
		endif()
		file(GLOB_RECURSE QVR_VK_PACK_IN CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../shaders/*"
			"${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/vulkan/pack*.py")
		add_custom_command(OUTPUT "${QVR_VK_SHADERS}/pack.stamp"
			COMMAND "${Python3_EXECUTABLE}" "${QVR_VK_PACK}" --platform ${QVR_VK_PLATFORM} ${QVR_VK_PACK_ARGS} --out "${QVR_VK_SHADERS}"
				--stamp "${QVR_VK_SHADERS}/pack.stamp"
			DEPENDS ${QVR_VK_PACK_IN} "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/qvr_paths.py"
				"${CMAKE_CURRENT_LIST_DIR}/../vk/qvk.h" "${CMAKE_CURRENT_LIST_DIR}/../vk/qvk_vertex.inc"
			BYPRODUCTS "${QVR_VK_SHADERS}/qvk_programs.h" "${QVR_VK_SHADERS}/qvk_pack_data.h" "${QVR_VK_SHADERS}/shaders.qvkpack"
			COMMENT "Quake VR shader pack (${QVR_VK_PLATFORM})"
			VERBATIM)
		add_custom_target(qvr_shaderpack DEPENDS "${QVR_VK_SHADERS}/pack.stamp")
		foreach(t ironwail qvr_client qvr_engine_client)
			add_dependencies(${t} qvr_shaderpack)
		endforeach()
	endif()
	# The pipelines made at start, the list in the program (vr_shaderload.cpp): qvk_pipelines.h. Numbers: the compilers' strings are too short.
	set(QVR_VK_LIST "${CMAKE_CURRENT_LIST_DIR}/../shaders/pipelines.txt")
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${QVR_VK_LIST}")
	# Keep comments and table alignment in the source only. The reader needs one space between fields.
	file(READ "${QVR_VK_LIST}" text)
	string(REGEX REPLACE "#[^\n]*" "" text "${text}")
	string(REGEX REPLACE "[ \t]+" " " text "${text}")
	string(REGEX REPLACE " *\n+" "\n" text "${text}")
	string(HEX "${text}" text)
	string(REGEX REPLACE "(..)" "0x\\1," text "${text}")
	file(CONFIGURE OUTPUT "${QVR_VK_SHADERS}/qvk_pipelines.h" CONTENT "static const char qvk_pipelines_txt[] = {${text}0};\n" @ONLY)
	target_include_directories(ironwail PRIVATE "${QVR_VK_SHADERS}")
endif()

# The game code reads and writes the VM's memory as both floats and ints (a field stored as bits, then compared as a
# float: the VM's own loads and stores): no type-based alias analysis, as clang-cl's default on the PC. (Android's
# clang assumed an int store could not change a float field: the melee history index read stale after its increment,
# ArrayGet*mh_hfar out of bounds on the Quest, qcconv2.) No floating-point contraction (FMA): the floats the QuakeC VM
# computed (Android adds it to every file: android.cmake).
# Windows: C++23 itself, no exceptions, and line tables only for the debug information
# (stack traces, breakpoints by line; ~20% faster compiles: BUILD_SPEED.md, "Line tables only for the game code").
# QVR_NO_TESTS, or one game file a compile (QVR_GAME_UNITY 0: the release-check presets; questlink): named constants a
# file does not use (only its tests, or the generated string immediates) are left unused (-Wunused-const-variable, an error under
# the engine's /WX; a unity group hides it, since clang warns only for the main file's constants): not warned about.
set(QVR_GAME_NOTESTS_OPTS "")
if ((QVR_NO_TESTS OR QVR_GAME_UNITY EQUAL 0) AND NOT (MSVC AND NOT QVR_WINCLANG))
	set(QVR_GAME_NOTESTS_OPTS ";-Wno-unused-const-variable")
endif()
if (QVR_WINCLANG)
	set_source_files_properties(${QVR_GAME_COMPILED} PROPERTIES COMPILE_OPTIONS
		"/clang:-std=c++23;-Wno-overriding-option;-Wno-unused-command-line-argument;/clang:-ffp-contract=off;/clang:-gline-tables-only;/EHs-c-${QVR_GAME_NOTESTS_OPTS}")
elseif (MSVC)
	set_source_files_properties(${QVR_GAME_COMPILED} PROPERTIES COMPILE_OPTIONS "/clang:-ffp-contract=off")
else()
	set_source_files_properties(${QVR_GAME_COMPILED} PROPERTIES COMPILE_OPTIONS "-fno-strict-aliasing;-ffp-contract=off${QVR_GAME_NOTESTS_OPTS}")
endif()

if (NOT QVR_DEDICATED)
	# Dear ImGui v1.92.8 (Quake/thirdparty/imgui, MIT: its LICENSE.txt): the flat-screen tools' UI (vr_imgui.cpp, the Rig
	# Studio), the core and the SDL2 backend (its renderer: vr_imgui_qvk.cpp), a static library of its own (its own
	# warnings, no precompiled header). The VR files include it as "thirdparty/imgui/imgui.h" (the Quake folder is on their path).
	file(GLOB QVR_IMGUI_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../thirdparty/imgui/*.cpp")
	add_library(qvr_imgui STATIC ${QVR_IMGUI_SRC})
	target_include_directories(qvr_imgui PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../thirdparty/imgui")
	target_link_libraries(qvr_imgui PRIVATE SDL2::SDL2)
	set_target_properties(qvr_imgui PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
	if(QVR_WINCLANG) # (warnings off, /clang:-O1 /Ob1 outside Debug)
		target_compile_options(qvr_imgui PRIVATE /w "$<$<NOT:$<CONFIG:Debug>>:/clang:-O1;/Ob1>")
	elseif(NOT MSVC) # (tools-only UI: -O1 outside Debug halves its compile time, as clang-cl's /clang:-O1 /Ob1)
		target_compile_options(qvr_imgui PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O1>)
	endif()
	target_link_libraries(ironwail PRIVATE qvr_imgui ${CMAKE_DL_LIBS}) # (dl: the engine's own dlopen, on Linux)
endif()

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
	target_compile_options(qvr_box3d PRIVATE -Wno-overriding-option /clang:-ffp-contract=off)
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

if (NOT QVR_DEDICATED)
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
endif()

if (QVR_WINCLANG)
	# curl (external/curl/README.md): the engine's downloads (Quake/filelist.c), a static library instead of libcurl.dll and
	# libz.dll: HTTP and HTTPS only, with Windows' own TLS (qvr/curl_config.h). Always optimised, Debug too; warnings off
	# (vendored code). Linux links the system's libcurl (the top-level CMakeLists.txt, which links CURL::libcurl on both).
	set(QVR_CURL_DIR "${CMAKE_CURRENT_LIST_DIR}/external/curl")
	file(GLOB_RECURSE QVR_CURL_SRC CONFIGURE_DEPENDS "${QVR_CURL_DIR}/lib/*.c")
	add_library(qvr_curl STATIC ${QVR_CURL_SRC})
	target_include_directories(qvr_curl PUBLIC "${QVR_CURL_DIR}/include" PRIVATE "${QVR_CURL_DIR}/qvr" "${QVR_CURL_DIR}/lib")
	target_compile_definitions(qvr_curl PUBLIC CURL_STATICLIB PRIVATE NDEBUG BUILDING_LIBCURL HAVE_CONFIG_H
		_CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
	target_compile_options(qvr_curl PRIVATE /O2 /Ob2 /RTC- /w)
	target_link_libraries(qvr_curl PUBLIC ws2_32 iphlpapi bcrypt crypt32 secur32 advapi32)
	add_library(CURL::libcurl ALIAS qvr_curl)
	set(CURL_FOUND TRUE)
endif()

if (NOT QVR_DEDICATED)
	# stb_vorbis (external/stb_vorbis/README.md): the Ogg Vorbis music decoder of a build without libvorbisfile (the
	# Quest's: snd_vorbis.c, VORBIS_USE_STB from the top-level CMakeLists.txt); a build with it has stb_vorbis too, for the
	# fake-Android mode (-fakeandroid, QVR_STB_VORBIS). One C file, always optimised, warnings off (vendored code),
	# its file calls mapped to the engine's FS_* by Quake/vr/stb_vorbis.c, which includes it.
	add_library(qvr_stb_vorbis STATIC "${CMAKE_CURRENT_LIST_DIR}/stb_vorbis.c")
	target_include_directories(qvr_stb_vorbis PRIVATE "${CMAKE_CURRENT_LIST_DIR}/..")
	if (MSVC)
		target_compile_options(qvr_stb_vorbis PRIVATE /O2 /Ob2 /RTC- /w)
	else()
		target_compile_options(qvr_stb_vorbis PRIVATE -O2 -w)
		target_link_libraries(qvr_stb_vorbis PUBLIC m)
	endif()
	target_link_libraries(ironwail PRIVATE qvr_stb_vorbis)
	target_compile_definitions(ironwail PRIVATE QVR_STB_VORBIS)
endif()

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
# Windows (clang-cl, the static C runtime): vr_crtheap.c defines malloc and the rest, on 64-bit only. Elsewhere: mimalloc's own override (MI_MALLOC_OVERRIDE: malloc and the rest defined in the executable,
# which the shared libraries' calls bind to as well); not on macOS (its static override does not take there).
# OFF: the C library's heap, untouched; at run time on Windows -nomimalloc or QVR_MIMALLOC=0 does the same.
if (APPLE OR (WIN32 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8))
	set(QVR_MIMALLOC_DEFAULT OFF)
else()
	set(QVR_MIMALLOC_DEFAULT ON)
endif()
option(QVR_MIMALLOC "mimalloc as the process's heap (malloc/free, new/delete)" ${QVR_MIMALLOC_DEFAULT})
set(QVR_CRTHEAP_SRC "${CMAKE_CURRENT_LIST_DIR}/vr_crtheap.c" "${CMAKE_CURRENT_LIST_DIR}/vr_crtheap_info.c")
# The process allocator and heap telemetry are common to client and server.
# Keep the overrides as individual objects with their own compile options.
target_sources(qvr_engine_shared PRIVATE ${QVR_CRTHEAP_SRC})
set_source_files_properties(${QVR_CRTHEAP_SRC} PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
set_source_files_properties(${QVR_CRTHEAP_SRC} PROPERTIES SKIP_PRECOMPILE_HEADERS ON INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/external/mimalloc/include")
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

if (QVR_WINCLANG AND NOT QVR_DEDICATED)
	# qvr_dlss.dll: the optional DLSS module (dlss/qvr_dlss_module.cpp; docs/vr-port/TEMPORAL.md 3.3,
	# 9a.7), beside the exe. Only our code (no NVIDIA header, library or object: Misc/quakevr/dlss_module_check.py checks
	# the DLL after every link). Always optimised with the release C runtime (static), Debug too.
	add_library(qvr_dlss SHARED "${CMAKE_CURRENT_LIST_DIR}/dlss/qvr_dlss_module.cpp")
	set_target_properties(qvr_dlss PROPERTIES MSVC_RUNTIME_LIBRARY MultiThreaded)
	target_compile_definitions(qvr_dlss PRIVATE NDEBUG)
	target_compile_options(qvr_dlss PRIVATE /clang:-std=c++20 /EHs-c- /O2 /W3)
	target_link_libraries(qvr_dlss PRIVATE advapi32)
	find_package(Python3 COMPONENTS Interpreter)
	if (Python3_FOUND)
		add_custom_command(TARGET qvr_dlss POST_BUILD
			COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/../../Misc/quakevr/dlss_module_check.py" $<TARGET_FILE:qvr_dlss>
			VERBATIM)
	endif()

	# qvr_doom.dll: Doom on the wrist gadget (docs/vr-port/DOOM.md), the vendored doomgeneric
	# (external/doomgeneric, GPL-2) and its glue (doom/qvr_doom_dll.c), a DLL of its own loaded by vr_doom.cpp on first
	# use. C, the static C runtime, always optimised, Doom's own warnings off (upstream's code).
	file(GLOB QVR_DOOM_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/external/doomgeneric/*.c")
	list(REMOVE_ITEM QVR_DOOM_SRC "${CMAKE_CURRENT_LIST_DIR}/external/doomgeneric/mus2mid.c") # (not built: unused)
	add_library(qvr_doom SHARED ${QVR_DOOM_SRC} "${CMAKE_CURRENT_LIST_DIR}/doom/qvr_doom_dll.c")
	# (its glue calls the C library's own malloc, vfprintf, ...: qvr_doom_force.h renames them in the other files only)
	set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/doom/qvr_doom_dll.c" PROPERTIES COMPILE_DEFINITIONS QVR_DOOM_GLUE)
	set_target_properties(qvr_doom PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	target_include_directories(qvr_doom PRIVATE "${CMAKE_CURRENT_LIST_DIR}/external/doomgeneric" "${CMAKE_CURRENT_LIST_DIR}/doom")
	target_compile_definitions(qvr_doom PRIVATE QVR_DOOM QVR_DOOM_BUILD FEATURE_SOUND DOOMGENERIC_RESX=320
		DOOMGENERIC_RESY=200 _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE NDEBUG)
	target_compile_options(qvr_doom PRIVATE /O2 /Oi /Gy /w /FIqvr_doom_force.h)

endif()

if (QVR_WINCLANG)
	# The Tracy builds (CMakePresets.json: release-tracy, release-tracyfull): the Tracy client (external/tracy/TracyClient.cpp: a library of its own,
	# C++17, upstream's warnings off, no precompiled header) and Tracy's defines in what the engine compiles (the
	# engine, the game, ImGui, Box3D with BOX3D_PROFILE, stb_vorbis), dbghelp linked; on demand, localhost only.
	# Release-Tracy is ThinLTO (the preset inherits release-lto), Release-TracyFull is not and adds call stacks (8) and
	# system tracing.
	option(QVR_TRACY "Windows: the Tracy profiler's client (presets release-tracy, release-tracyfull)" OFF)
	set(QVR_TRACY_CALLSTACK 0 CACHE STRING "Tracy: the zones' call stack depth (Release-TracyFull: 8; 0: none)")
	option(QVR_TRACY_SYSTEM_TRACING "Tracy: sampling, context switches and system tracing (Release-TracyFull)" OFF)
	if (QVR_TRACY)
		add_library(qvr_tracy STATIC "${CMAKE_CURRENT_LIST_DIR}/external/tracy/TracyClient.cpp")
		target_compile_options(qvr_tracy PRIVATE /clang:-std=c++17 /clang:-w)
		set(QVR_TRACY_DEFS QVR_TRACY TRACY_ENABLE TRACY_ON_DEMAND TRACY_ONLY_LOCALHOST TRACY_NO_CRASH_HANDLER BOX3D_PROFILE)
		if (NOT QVR_TRACY_SYSTEM_TRACING)
			list(APPEND QVR_TRACY_DEFS TRACY_NO_SYSTEM_TRACING TRACY_NO_CONTEXT_SWITCH TRACY_NO_SAMPLING)
		endif()
		if (QVR_TRACY_CALLSTACK)
			list(APPEND QVR_TRACY_DEFS "TRACY_CALLSTACK=${QVR_TRACY_CALLSTACK}")
		endif()
		foreach(t ironwail qvr_imgui qvr_box3d qvr_stb_vorbis qvr_tracy)
			if (NOT TARGET ${t})
				continue()
			endif()
			target_compile_definitions(${t} PRIVATE ${QVR_TRACY_DEFS})
			target_include_directories(${t} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/external/tracy")
		endforeach()
		target_link_libraries(ironwail PRIVATE qvr_tracy dbghelp)
	endif()
endif()

# Unity builds for the engine (docs/vr-port/BUILD_SPEED.md, "Unity builds for the whole engine"): CMake's own
# (UNITY_BUILD, GROUP mode) over the VR module's .cpp files and the engine's .c files, C and C++ apart, in the groups
# Misc/quakevr/engine_unity.py picks: up to 2 x QVR_UNITY_BATCH consecutive files balanced by compile weight, cut where a
# file would see another member's file-local names (a clash CMake's BATCH mode can't see). Files with source options
# of their own (the menu's, the game's, vr_qccpp.cpp, the allocator's) and those the script keeps alone compile on
# their own; the game code has its own groups (QVR_GAME_UNITY, game_unity.py: its per-file namespaces need renaming
# macros). QVR_UNITY=OFF: one file a compile (the compdb preset, for clangd). Before every build that changed an
# engine source the groups are worked out again (cached: one changed file is read); when they change, the build stops
# once ("QVR-GAMEUNITY: ... build again", the marker build.sh and qvr.ps1 retry on) and the next configures anew.
# Zancle's library: CMake's BATCH mode (its files are clash-free).
option(QVR_UNITY "Quake VR: unity builds for the engine (CMake's UNITY_BUILD; OFF: one file a compile)" ON)
set(QVR_UNITY_BATCH 8 CACHE STRING "Quake VR: the engine's unity groups, about N files a group (up to 2N)")
if (QVR_UNITY AND QVR_UNITY_BATCH GREATER 0 AND NOT CMAKE_VERSION VERSION_LESS 3.18)
	find_package(Python3 COMPONENTS Interpreter)
endif()
if (QVR_UNITY AND QVR_UNITY_BATCH GREATER 0 AND Python3_Interpreter_FOUND)
	function(qvr_group_engine target suffix)
		set(QVR_EU_DIR "${CMAKE_BINARY_DIR}/engineunity${suffix}")
		get_filename_component(QVR_EU_BASE "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
		set(QVR_EU_CANDIDATES ${ARGN})
		list(FILTER QVR_EU_CANDIDATES INCLUDE REGEX "\\.(c|cpp)$")
		set(QVR_EU_ITEMS "")
		set(QVR_EU_FILES "")
		foreach(f ${QVR_EU_CANDIDATES})
			set(own "")
			foreach(p COMPILE_OPTIONS COMPILE_DEFINITIONS COMPILE_FLAGS INCLUDE_DIRECTORIES SKIP_PRECOMPILE_HEADERS SKIP_UNITY_BUILD_INCLUSION)
				get_source_file_property(v "${f}" ${p})
				if (v)
					set(own "${p}")
				endif()
			endforeach()
			if (own STREQUAL "")
				file(RELATIVE_PATH r "${QVR_EU_BASE}" "${f}")
				string(APPEND QVR_EU_ITEMS "${r}\n")
				list(APPEND QVR_EU_FILES "${f}")
			endif()
		endforeach()
		file(MAKE_DIRECTORY "${QVR_EU_DIR}")
		file(CONFIGURE OUTPUT "${QVR_EU_DIR}/items.txt" CONTENT "${QVR_EU_ITEMS}" @ONLY)
		set(QVR_EU_SCRIPT "${QVR_EU_BASE}/Misc/quakevr/engine_unity.py")
		set(QVR_EU_ARGS "${QVR_UNITY_BATCH}" "${QVR_EU_DIR}/items.txt" "${QVR_EU_DIR}")
		execute_process(COMMAND "${Python3_EXECUTABLE}" "${QVR_EU_SCRIPT}" ${QVR_EU_ARGS} WORKING_DIRECTORY "${QVR_EU_BASE}"
			RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE out)
		if (NOT rc EQUAL 0)
			message(FATAL_ERROR "engine_unity.py failed: ${out}")
		endif()
		string(STRIP "${out}" out)
		message(STATUS "Quake VR: ${out}")
		file(READ "${QVR_EU_DIR}/groups.txt" QVR_EU_GROUPS_TEXT)
		file(CONFIGURE OUTPUT "${QVR_EU_DIR}/configured.txt" CONTENT "${QVR_EU_GROUPS_TEXT}" @ONLY)
		file(STRINGS "${QVR_EU_DIR}/groups.txt" QVR_EU_LINES)
		foreach(l ${QVR_EU_LINES})
			string(REPLACE "\t" ";" l "${l}")
			list(GET l 0 grp)
			list(GET l 1 it)
			set_property(SOURCE "${QVR_EU_BASE}/${it}" PROPERTY UNITY_GROUP "${grp}")
		endforeach()
		# (the unity files include the sources by paths relative to the repository's root, CMake 4.0 and later: the same
		# text in every worktree, so ccache shares their compiles)
		set_target_properties(${target} PROPERTIES UNITY_BUILD ON UNITY_BUILD_MODE GROUP UNITY_BUILD_RELOCATABLE ON)
		# A changed set of groups makes the next build configure again (this file is one of the configuration's inputs).
		set(QVR_EU_RECONF "${QVR_EU_DIR}/reconfigure.stamp")
		if (NOT EXISTS "${QVR_EU_RECONF}")
			file(WRITE "${QVR_EU_RECONF}" "")
		endif()
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${QVR_EU_RECONF}" "${QVR_EU_SCRIPT}")
		add_custom_command(OUTPUT "${QVR_EU_DIR}/groups.stamp"
			COMMAND "${CMAKE_COMMAND}" "-DPYTHON=${Python3_EXECUTABLE}" "-DSCRIPT=${QVR_EU_SCRIPT}" "-DBASE=${QVR_EU_BASE}"
				"-DDIR=${QVR_EU_DIR}" "-DARGS=${QVR_EU_ARGS}" -P "${CMAKE_CURRENT_LIST_DIR}/qvr_engine_unity.cmake"
			DEPENDS ${QVR_EU_FILES} "${QVR_EU_SCRIPT}" "${QVR_EU_DIR}/items.txt" "${CMAKE_CURRENT_LIST_DIR}/qvr_engine_unity.cmake"
			COMMENT "Quake VR engine unity groups"
			VERBATIM)
		add_custom_target(qvr_engine_unity${suffix} DEPENDS "${QVR_EU_DIR}/groups.stamp")
		add_dependencies(${target} qvr_engine_unity${suffix})
	endfunction()
	# The mixed host has only a handful of C sources. Compile them directly.
	foreach(side IN LISTS QVR_SIDES)
		string(TOLOWER "${side}" suffix)
		qvr_group_engine(qvr_${suffix} "_${suffix}" ${QVR_${side}_SRC})
		qvr_group_engine(qvr_engine_${suffix} "_engine_${suffix}" ${QVR_ENGINE_${side}_SRC})
	endforeach()
elseif (QVR_UNITY AND QVR_UNITY_BATCH GREATER 0)
	message(STATUS "Quake VR: no unity groups for the engine (no Python 3, or CMake older than 3.18): one file a compile")
endif()
if (QVR_UNITY AND QVR_UNITY_BATCH GREATER 0 AND NOT CMAKE_VERSION VERSION_LESS 3.16)
	set_target_properties(qvr_zancle PROPERTIES UNITY_BUILD ON UNITY_BUILD_MODE BATCH UNITY_BUILD_BATCH_SIZE 16
		UNITY_BUILD_RELOCATABLE ON)
endif()
