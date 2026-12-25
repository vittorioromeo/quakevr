#pragma once

// vr_ref.hpp -- the OpenGL reference of the Vulkan port (docs/vr-port/vulkan/DESIGN.md, "The reference"): the game as it
// is, with three tools the port's tree has no use for or has as its own.
//   vr_ref_files ...    which source files may draw (vr_ref.cpp): the port's pictures are compared with a reference that
//                       draws no more than the ported files do. QVR_REF_FILES in the environment does it from the start.
//   QVR_REF_PIPELINES   every (program, state, pass) a draw is made with, written to a file (vr_ref_pipelines.cpp):
//                       Misc/quakevr/vulkan/pipelines.py makes pipelines.txt of it.
//   vr_dump ...         an image's or a buffer's raw bytes (vr_ref_dump.cpp; docs/vr-port/vulkan/DUMP_NAMES.md).
// This file is on the branch agent/vkref alone: it lands nowhere.

#include "q_defs.h"
#include "q_gl.h"
#include "Zancle/String/String.hpp"

namespace qvr::ref
{

void registerCommands(); // vr_ref_files, vr_dump, vr_dump_test

// Whether the draw calls are noted (QVR_REF_PIPELINES), and one noted: its site, its primitives (0: a dispatch).
[[nodiscard]] bool recordingPipelines();
void               notePipeline(const char* file, int line, unsigned mode);

void dump_f();
void dumpTest_f();

[[nodiscard]] za::String labelOf(GLenum kind, GLuint name); // an object's GL label ("" none)
[[nodiscard]] za::String formatName(GLint internalFormat);  // "RGBA8"; "0x..." for one not known here

} // namespace qvr::ref
