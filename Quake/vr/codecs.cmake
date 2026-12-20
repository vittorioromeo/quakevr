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

# mpg123 1.34.1's decoder, the portable C one (external/mpg123/README.md): snd_mpg123.c
set(QVR_MPG123_DIR "${QVR_CODEC_DIR}/mpg123/src")
add_library(qvr_mpg123 STATIC "${QVR_MPG123_DIR}/compat/compat.c" "${QVR_MPG123_DIR}/compat/compat_str.c")
foreach(qvr_part parse frame format dct64 equalizer id3 optimize readers tabinit libmpg123 index layer1 layer2 layer3
		ntom synth stringbuf feature lfs_wrap dither)
	target_sources(qvr_mpg123 PRIVATE "${QVR_MPG123_DIR}/libmpg123/${qvr_part}.c")
endforeach()
target_include_directories(qvr_mpg123 PUBLIC "${QVR_MPG123_DIR}/include"
	PRIVATE "${QVR_CODEC_DIR}/mpg123/qvr" "${QVR_MPG123_DIR}/libmpg123" "${QVR_MPG123_DIR}/compat" "${QVR_MPG123_DIR}")
qvr_codec_library(qvr_mpg123)
target_link_libraries(qvr_mpg123 PUBLIC shlwapi)
add_library(PkgConfig::PC_MPG123 ALIAS qvr_mpg123)
set(PC_MPG123_FOUND TRUE)
list(APPEND QVR_CODEC_INCLUDES "${QVR_MPG123_DIR}/include")
list(APPEND QVR_CODEC_DLLS_GONE "libmpg123-0.dll")

# libogg 1.3.6 (external/ogg/README.md) and opusfile 0.12 (external/opusfile/README.md) on the tree's Opus (vr.cmake's
# qvr_opus, voice chat's): snd_opus.c
add_library(qvr_ogg STATIC "${QVR_CODEC_DIR}/ogg/src/framing.c" "${QVR_CODEC_DIR}/ogg/src/bitwise.c")
target_include_directories(qvr_ogg PUBLIC "${QVR_CODEC_DIR}/ogg/include")
qvr_codec_library(qvr_ogg)
add_library(qvr_opusfile STATIC "${QVR_CODEC_DIR}/opusfile/src/opusfile.c" "${QVR_CODEC_DIR}/opusfile/src/info.c"
	"${QVR_CODEC_DIR}/opusfile/src/internal.c" "${QVR_CODEC_DIR}/opusfile/src/stream.c")
target_include_directories(qvr_opusfile PUBLIC "${QVR_CODEC_DIR}/opusfile/include")
target_compile_definitions(qvr_opusfile PRIVATE OP_HAVE_LRINTF)
target_link_libraries(qvr_opusfile PUBLIC qvr_ogg qvr_opus)
qvr_codec_library(qvr_opusfile)
add_library(PkgConfig::PC_OPUSFILE ALIAS qvr_opusfile)
set(PC_OPUSFILE_FOUND TRUE)
list(APPEND QVR_CODEC_INCLUDES "${QVR_CODEC_DIR}/opusfile/include" "${QVR_CODEC_DIR}/ogg/include")
list(APPEND QVR_CODEC_DLLS_GONE "libopusfile-0.dll" "libopus-0.dll")

# libxmp-lite 4.7.4 (external/libxmp-lite/README.md): snd_xmp.c (MOD, S3M, XM and IT music; UMX's inside, snd_umx.c)
file(GLOB QVR_XMP_SRC CONFIGURE_DEPENDS "${QVR_CODEC_DIR}/libxmp-lite/src/*.c" "${QVR_CODEC_DIR}/libxmp-lite/src/loaders/*.c")
add_library(qvr_xmp STATIC ${QVR_XMP_SRC})
target_include_directories(qvr_xmp PUBLIC "${QVR_CODEC_DIR}/libxmp-lite/include/libxmp-lite")
target_compile_definitions(qvr_xmp PUBLIC LIBXMP_STATIC PRIVATE LIBXMP_CORE_PLAYER _USE_MATH_DEFINES)
qvr_codec_library(qvr_xmp)
add_library(PkgConfig::PC_XMP ALIAS qvr_xmp)
set(PC_XMP_FOUND TRUE)
list(APPEND QVR_CODEC_INCLUDES "${QVR_CODEC_DIR}/libxmp-lite/include/libxmp-lite")
list(APPEND QVR_CODEC_DLLS_GONE "libxmp.dll")

# Ogg Vorbis: the tree's stb_vorbis (vr.cmake's qvr_stb_vorbis, the Quest's decoder), not libvorbisfile (the top-level
# CMakeLists.txt sets PC_VORBISFILE_FOUND false): the soundtrack's tracks decode within one step of 32768 of it, the
# same length (staticlibs, 2026-12-20).
list(APPEND QVR_CODEC_DLLS_GONE "libvorbisfile-3.dll" "libvorbis-0.dll" "libogg-0.dll")
