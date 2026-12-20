/* Quake VR's config.h for FLAC's decoder (README.md): what FLAC's CMake build would write for Windows x64 with clang-cl
   (config.cmake.h.in), without Ogg, without the programs, single-threaded (the decoder does not use threads). */
#define CPU_IS_BIG_ENDIAN 0
#define CPU_IS_LITTLE_ENDIAN 1
#define ENABLE_64_BIT_WORDS 1
#define FLAC__ALIGN_MALLOC_DATA 1
#define OGG_FOUND 0
#define FLAC__HAS_OGG 0
#define FLAC__HAS_X86INTRIN 1
#define FLAC__HAS_NEONINTRIN 0
#define FLAC__HAS_A64NEONINTRIN 0
#define FLAC__USE_AVX
#define HAVE_LROUND 1
#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_MEMORY_H 1
#define PACKAGE_VERSION "1.5.0"
#define _USE_MATH_DEFINES
