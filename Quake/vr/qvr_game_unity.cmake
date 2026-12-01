# qvr_game_unity.cmake -- the game code's unity groups before a build (vr.cmake, QVR_GAME_UNITY; quakevr.props's
# QvrGameUnity target the same): runs Misc/quakevr/game_unity.py again (it rewrites a group file only when its text
# changes), then compares the groups with those the configuration builds (configured.txt). The same: groups.stamp,
# done. Different (a file joined or left a group's name, or started compiling on its own): the configuration's stamp is
# touched, so the next build configures again with the new groups, and this build stops here.
#   cmake -DPYTHON=<python> -DSCRIPT=<game_unity.py> -DVSDIR=<Windows/VisualStudio> -DDIR=<gameunity> -DARGS=<args> -P qvr_game_unity.cmake
execute_process(COMMAND "${PYTHON}" "${SCRIPT}" ${ARGS} WORKING_DIRECTORY "${VSDIR}" RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE out)
if (NOT rc EQUAL 0)
	message(FATAL_ERROR "game_unity.py failed: ${out}")
endif()
file(READ "${DIR}/reps.txt" reps)
file(READ "${DIR}/solo.txt" solo)
file(READ "${DIR}/configured.txt" configured)
if (NOT "${reps}--\n${solo}" STREQUAL "${configured}")
	file(TOUCH "${DIR}/reconfigure.stamp")
	message(FATAL_ERROR "QVR-GAMEUNITY: the game code's unity groups changed (${out}): build again (CMake configures anew first)")
endif()
file(TOUCH "${DIR}/groups.stamp")
