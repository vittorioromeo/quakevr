# QVR: the music codecs linked into the Windows engine (staticlibs: static libraries from vendored sources in
# external/<name>, each README.md there) instead of Windows/codecs/x64's DLLs. Included by the top-level CMakeLists.txt
# before Windows/cmake-modules/FindBundledCODECS.cmake, Windows with clang-cl only: each PC_<codec>_FOUND set here and
# its PkgConfig::PC_<codec> target keep that module from making its DLL's target. Always optimised, Debug too; warnings
# off (vendored code). QVR_CODEC_INCLUDES: their headers, ahead of Windows/codecs/include's older copies (the
# top-level CMakeLists.txt); QVR_CODEC_DLLS_GONE: the DLLs they replace, never copied beside the exe.
set(QVR_CODEC_DIR "${CMAKE_CURRENT_LIST_DIR}/external")
set(QVR_CODEC_INCLUDES "")
set(QVR_CODEC_DLLS_GONE "")

function(qvr_codec_library lib)
	target_compile_options(${lib} PRIVATE /O2 /Ob2 /RTC- /w)
	target_compile_definitions(${lib} PRIVATE NDEBUG _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
endfunction()

# FLAC 1.5.0's decoder (external/flac/README.md): snd_flac.c
file(GLOB QVR_FLAC_SRC CONFIGURE_DEPENDS "${QVR_CODEC_DIR}/flac/src/libFLAC/*.c" "${QVR_CODEC_DIR}/flac/src/share/win_utf8_io/*.c")
add_library(qvr_flac STATIC ${QVR_FLAC_SRC})
target_include_directories(qvr_flac PUBLIC "${QVR_CODEC_DIR}/flac/include"
	PRIVATE "${QVR_CODEC_DIR}/flac/qvr" "${QVR_CODEC_DIR}/flac/src/libFLAC/include")
target_compile_definitions(qvr_flac PUBLIC FLAC__NO_DLL PRIVATE HAVE_CONFIG_H)
qvr_codec_library(qvr_flac)
add_library(PkgConfig::PC_FLAC ALIAS qvr_flac)
set(PC_FLAC_FOUND TRUE)
list(APPEND QVR_CODEC_INCLUDES "${QVR_CODEC_DIR}/flac/include")
list(APPEND QVR_CODEC_DLLS_GONE "libFLAC-8.dll")
