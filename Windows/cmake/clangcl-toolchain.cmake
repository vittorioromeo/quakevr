# clangcl-toolchain.cmake -- Quake VR's Windows toolchain for CMake + Ninja (CMakePresets.json: release, debug): the
# same compiler as the Visual Studio projects (quakevr.toolset.props: the ClangCL toolset), Visual Studio's own clang-cl,
# linked by lld-link, its resources by llvm-rc, MSBuild not involved (docs/vr-port/BUILD_SPEED.md, "Building with CMake
# on Windows"). clang-cl finds Visual Studio's C++ library and the Windows SDK by itself, so no developer prompt is needed.
#
# The LLVM folder: QVR_LLVM_DIR (cache or environment), else Visual Studio's (VC/Tools/Llvm/x64/bin: VSINSTALLDIR when
# run from a developer prompt or Visual Studio, else the newest install vswhere knows with the C++ Clang tools).
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)

if (NOT QVR_LLVM_DIR AND DEFINED ENV{QVR_LLVM_DIR})
	set(QVR_LLVM_DIR "$ENV{QVR_LLVM_DIR}")
endif()
if (NOT QVR_LLVM_DIR)
	set(_qvr_vs "")
	if (DEFINED ENV{VSINSTALLDIR} AND EXISTS "$ENV{VSINSTALLDIR}/VC/Tools/Llvm/x64/bin/clang-cl.exe")
		set(_qvr_vs "$ENV{VSINSTALLDIR}")
	else()
		set(_qvr_pf86 "ProgramFiles(x86)")
		set(_qvr_vswhere "$ENV{${_qvr_pf86}}/Microsoft Visual Studio/Installer/vswhere.exe")
		if (EXISTS "${_qvr_vswhere}")
			execute_process(COMMAND "${_qvr_vswhere}" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang
				-property installationPath OUTPUT_VARIABLE _qvr_vs OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
		endif()
	endif()
	if (_qvr_vs)
		file(TO_CMAKE_PATH "${_qvr_vs}" _qvr_vs)
		set(QVR_LLVM_DIR "${_qvr_vs}/VC/Tools/Llvm/x64/bin")
	endif()
endif()
if (NOT EXISTS "${QVR_LLVM_DIR}/clang-cl.exe")
	message(FATAL_ERROR "Quake VR: no clang-cl found (Visual Studio's \"C++ Clang tools for Windows\" component, VC/Tools/Llvm/x64/bin); set QVR_LLVM_DIR to the folder that has clang-cl.exe")
endif()
set(QVR_LLVM_DIR "${QVR_LLVM_DIR}" CACHE PATH "The LLVM tools' folder (clang-cl, lld-link, llvm-rc, llvm-lib, llvm-mt)")

set(CMAKE_C_COMPILER "${QVR_LLVM_DIR}/clang-cl.exe")
set(CMAKE_CXX_COMPILER "${QVR_LLVM_DIR}/clang-cl.exe")
set(CMAKE_LINKER "${QVR_LLVM_DIR}/lld-link.exe")
set(CMAKE_AR "${QVR_LLVM_DIR}/llvm-lib.exe")
set(CMAKE_RC_COMPILER "${QVR_LLVM_DIR}/llvm-rc.exe")
set(CMAKE_MT "${QVR_LLVM_DIR}/llvm-mt.exe")
# Ninja: on the PATH (a developer prompt, Visual Studio), else the one Visual Studio ships beside its CMake.
if (NOT CMAKE_MAKE_PROGRAM)
	get_filename_component(_qvr_cmake_bin "${CMAKE_COMMAND}" DIRECTORY)
	find_program(CMAKE_MAKE_PROGRAM ninja HINTS "${_qvr_cmake_bin}/../../Ninja" "${QVR_LLVM_DIR}/../../../../../Common7/IDE/CommonExtensions/Microsoft/CMake/Ninja")
endif()
