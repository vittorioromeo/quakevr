# qvr_engine_unity.cmake -- the engine's unity groups before a build (vr.cmake, QVR_UNITY): runs
# Misc/quakevr/engine_unity.py again (it rewrites groups.txt only when its text changes), then compares the groups with
# those the configuration builds (configured.txt). The same: groups.stamp, done. Different (an edit added a clash, a file
# came or went): the configuration's stamp is touched, so the next build configures again with the new groups, and this
# build stops here (the marker QVR-GAMEUNITY: build.sh and qvr.ps1 build again once).
#   cmake -DPYTHON=<python> -DSCRIPT=<engine_unity.py> -DBASE=<the repository root> -DDIR=<engineunity> -DARGS=<args> -P qvr_engine_unity.cmake
execute_process(COMMAND "${PYTHON}" "${SCRIPT}" ${ARGS} WORKING_DIRECTORY "${BASE}" RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE out)
if (NOT rc EQUAL 0)
	message(FATAL_ERROR "engine_unity.py failed: ${out}")
endif()
file(READ "${DIR}/groups.txt" groups)
file(READ "${DIR}/configured.txt" configured)
if (NOT "${groups}" STREQUAL "${configured}")
	file(TOUCH "${DIR}/reconfigure.stamp")
	message(FATAL_ERROR "QVR-GAMEUNITY: the engine's unity groups changed (${out}): build again (CMake configures anew first)")
endif()
file(TOUCH "${DIR}/groups.stamp")
