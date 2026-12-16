// One MD5 reader for joint validation and the optional glove meshes.
#pragma once
#include "vr_handrig.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::handrig
{
struct Md5Joint
{
    za::String name;
    long       parent{0};
    float      pos[3]{};
    float      quat[3]{};
};

struct Md5Weight
{
    long   joint{0};
    float  bias{0.f};
    double offset[3]{}; // read in double: see the top
};

struct Md5Vert
{
    long  first{0}, count{0};
    float st[2]{}; // (the gloves' shells: where their skin mask is read)
};

struct Md5Mesh
{
    za::Vector<Md5Joint>          joints;
    za::Vector<Md5Vert>           verts;
    za::Vector<za::Array<int, 3>> tris;
    za::Vector<Md5Weight>         weights;
    za::String                    shader; // (the gloves' shells use it too: the hand's skins)
};

za::String md5Format(const char* fmt, ...);
bool       parseMesh(Shape readingShape, const char* text, Md5Mesh& mesh, za::String& error);
} // namespace qvr::handrig
