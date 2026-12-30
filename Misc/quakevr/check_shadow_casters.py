import argparse
import shutil
import qvr_paths
from pathlib import Path
import subprocess

# Compile the actual collection functions against small engine fixtures. The reference is the
# pre-optimization implementation; entity identities and complete ordered index streams must match.
p = argparse.ArgumentParser()
p.add_argument('--compiler')

a = p.parse_args()
if not a.compiler:
    a.compiler = shutil.which('clang-cl') or str(Path(qvr_paths.find_llvm()) / 'clang-cl.exe')
root = Path(__file__).resolve().parents[2]
source = (root / 'Quake/vr/vr_lighting.cpp').read_text()
reference = (root / 'Misc/quakevr/shadow_caster_reference.inc').read_text()

def function(text, name):
    start = text.rindex('\n', 0, text.index(' ' + name + '(')) + 1
    opening = text.index('{', start)
    depth = 1
    end = opening + 1
    while depth:
        depth += (text[end] == '{') - (text[end] == '}')
        end += 1
    return text[start:end]

header = r'''
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "glm/glm.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstring>
struct texture_t {}; struct texinfo_t { int texnum; };
constexpr int SURF_DRAWFENCE = 8, SURF_DRAWSKY = 1, SURF_DRAWTURB = 2, mod_brush = 1, mod_alias = 2;
struct msurface_t { int flags, numedges, vbo_firstvert; float mins[3], maxs[3]; texinfo_t* texinfo; };
struct model_t { int type; bool submodel, runtime; float mins[3], maxs[3]; msurface_t* surfaces;
    int firstmodelsurface, nummodelsurfaces; int brush_kind = 0; texture_t** textures = nullptr; };
using qmodel_t = model_t;
constexpr int MOD_BRUSH_RUNTIME_GROUP = 1, ENTLIST_BRUSH = 1;
bool Mod_IsBspSubmodel(const model_t* m) { return m->submodel && !m->runtime; }
bool Mod_IsInlineBrush(const model_t* m) { return m->submodel; }
namespace geom { glm::vec3 vec(const float* p) { return {p[0],p[1],p[2]}; } }
struct entity_t { model_t* model; double msgtime; float origin[3], scale, angles[3]; };
struct mplane_t { float normal[3], dist; };
struct mnode_t { int contents; mplane_t* plane; unsigned firstsurface, numsurfaces; mnode_t* children[2]; };
struct { model_t* worldmodel; int num_entities; double mtime[2]; } cl;
entity_t cl_entities[193], copies[16];
namespace collectfx { constexpr int maxCopies = 16; entity_t* liveCopy(int i) { return copies[i].model ? &copies[i] : nullptr; } }
namespace qvr {
namespace modelmeta { enum class Trait { Submodel }; bool has(model_t* m, Trait) { return m->submodel; } }
namespace brushes { bool isRuntime(model_t* m) { return m->runtime; } }
}
float VR_EntityScale(const entity_t* e) { return e->scale; }
namespace entlists {
std::vector<int> here(int) { std::vector<int> all; for (int i=1;i<cl.num_entities;++i) all.push_back(i); return all; }
}
using Fences = za::Vector<const msurface_t*>;
struct { Fences fences; } casterScratch;

'''
body = header + source[source.index('struct BrushCaster\n'):source.index('za::Vector<BrushCaster> brushCasters;')]
body += source[source.index('struct BrushCandidate\n'):source.index('void collectBrushCandidates(')]
for name, text in [('reference', reference), ('current', source)]:
    body += '\nnamespace ' + name + ' {\nza::Vector<uint32_t> indices;\nza::Vector<BrushCaster> brushCasters;\n'
    if name == 'current':
        for f in ['addPolygon', 'appendFences', 'modelReach', 'boxNear']:
            body += function(text, f) + '\n'
    for f in ['addSurface', 'collectWorld', 'touches', 'collectBrushes']:
        body += function(text, f) + '\n'
    if name == 'current':
        body += function(text, 'collectBrushCandidates') + '\n'
    body += '}\n'
body += r'''
uint32_t seed = 7;
uint32_t randomValue() { seed = seed * 1664525u + 1013904223u; return seed; }
float number() { return float(int(randomValue() % 1024) - 512); }
void require(bool b, const char* what) { if(!b) { std::fprintf(stderr, "FAIL %s\n", what); std::exit(1); } }
void compare()
{
    require(reference::indices.size() == current::indices.size(), "index count");
    require(reference::indices.empty() || std::memcmp(reference::indices.data(), current::indices.data(),
        reference::indices.size() * sizeof(uint32_t)) == 0, "ordered indices");
    require(reference::brushCasters.size() == current::brushCasters.size(), "caster count");
    for(size_t i=0; i<reference::brushCasters.size(); ++i) {
        const auto& a=reference::brushCasters[i]; const auto& b=current::brushCasters[i];
        require(a.e==b.e && a.first==b.first && a.count==b.count, "caster identity/order/range");
    }
}
int main()
{
    msurface_t surfaces[384]; model_t models[50]; mplane_t planes[15]; mnode_t nodes[31];
    size_t checked=0, output=0; Fences fences;
    for(int round=0; round<400; ++round) {
        for(auto& s: surfaces) {
            s.flags=randomValue()%8; s.numedges=int(randomValue()%130)-2;
            s.vbo_firstvert=int(randomValue()%1000000);
            for(int a=0;a<3;++a) { s.mins[a]=number(); s.maxs[a]=s.mins[a]+float(randomValue()%256); }
        }
        for(auto& m: models) {
            m.type=mod_brush; m.submodel=randomValue()%2; m.runtime=randomValue()%2;
            m.surfaces=surfaces; m.firstmodelsurface=randomValue()%370; m.nummodelsurfaces=1+randomValue()%14;
            for(int a=0;a<3;++a) { m.mins[a]=-float(randomValue()%128); m.maxs[a]=float(randomValue()%128); }
        }
        cl.worldmodel=&models[0]; cl.mtime[0]=round; cl.num_entities=193;
        for(auto& e:cl_entities) {
            e.model=randomValue()%5 ? &models[randomValue()%50] : nullptr; e.msgtime=round-(randomValue()%3==0);
            e.scale=float(randomValue()%12)*0.25f;
            for(int a=0;a<3;++a) { e.origin[a]=number(); e.angles[a]=number(); }
        }
        for(auto& e:copies) {
            e=cl_entities[randomValue()%193];
        }
        for(int i=0;i<31;++i) {
            auto& n=nodes[i]; n.contents=i<15?0:-1;
            if(i<15) { n.plane=&planes[i]; for(float& v:planes[i].normal) v=number()/512.f;
                planes[i].dist=number(); n.firstsurface=i*24; n.numsurfaces=24;
                n.children[0]=&nodes[i*2+1]; n.children[1]=&nodes[i*2+2]; }
        }
        BrushCandidates candidates; current::collectBrushCandidates(candidates);
        // A nested portal-camera invocation owns a different list; it must not overwrite this camera's candidates.
        cl.num_entities=4; BrushCandidates nested; current::collectBrushCandidates(nested); cl.num_entities=193;
        for(int light=0;light<20;++light) {
            auto& moving=cl_entities[light+1]; moving.scale+=0.1f; moving.origin[0]+=17.f;
            moving.angles[1]+=90.f; moving.msgtime=light%3 ? round : round-1;
            // Visibility and cached model-space bounds are sampled once per render invocation.
            candidates.clear();
            current::collectBrushCandidates(candidates);
            glm::vec3 p{number(),number(),number()}; const float radius=float(randomValue()%1200);
            reference::indices.clear(); current::indices.clear();
            reference::collectWorld(nodes,p,radius); current::collectWorld(nodes,p,radius,fences);
            reference::collectBrushes(p,radius,light%2); current::collectBrushes(candidates,p,radius,light%2);
            compare(); output+=current::indices.size(); ++checked;
        }
        // Mutate eligibility, models, transforms, visibility and world pointers between render invocations.
        for(int i=0;i<50;++i) if(i%3==0) models[i].type=mod_alias;
        cl.worldmodel=&models[1]; cl.num_entities=37; cl.mtime[0]+=1;
        for(int i=1;i<cl.num_entities;++i) {
            cl_entities[i].model=i%3 ? &models[(i+7)%50] : nullptr; cl_entities[i].msgtime=cl.mtime[0];
        }
        BrushCandidates next; current::collectBrushCandidates(next);
        reference::indices.clear(); current::indices.clear();
        reference::collectWorld(nodes,glm::vec3{0},512); current::collectWorld(nodes,glm::vec3{0},512,fences);
        reference::collectBrushes(glm::vec3{0},512,false); current::collectBrushes(next,glm::vec3{0},512,false);
        compare(); output+=current::indices.size(); ++checked;
    }
    // Large polygon, negative VBO base, zero-edge and sky/water guards; exercise growth from a nonempty prefix.
    for(int flags=0;flags<8;++flags) for(int edges=-2;edges<=8192;edges+=17) {
        reference::indices.clear(); current::indices.clear();
        msurface_t prefix{}; prefix.numedges=3; prefix.vbo_firstvert=42;
        reference::addSurface(&prefix); current::addSurface(&prefix,fences);
        msurface_t s{}; s.flags=flags; s.numedges=edges; s.vbo_firstvert=-123;
        reference::addSurface(&s); current::addSurface(&s,fences); compare(); ++checked;
    }
    require(fences.empty(),"solid scenes contain no cutouts");
    // Interleaved opaque and masked polygons on one brush. Never throw an entire
    // polygon into the opaque depth pass just because it has some covered pixels.
    texture_t masks[2];
    texture_t* textures[] = {&masks[0], &masks[1]};
    texinfo_t tex[] = {{0}, {1}};
    model_t brush{}; brush.type=mod_brush; brush.surfaces=surfaces; brush.textures=textures;
    brush.nummodelsurfaces=4;
    for (int i=0;i<4;i++) {
        auto& s=surfaces[i]; s={}; s.numedges=4; s.vbo_firstvert=4*i;
        s.flags=i==0 ? 0 : SURF_DRAWFENCE;
        s.texinfo=&tex[i%2];
    }
    entity_t owner{}; owner.model=&brush; owner.scale=1;
    for (auto& copy:copies) copy={};
    for (int turned=0;turned<2;turned++) {
        owner.angles[1]=90.f*turned;
        BrushCandidates candidates;
        cl.num_entities=2; cl_entities[1]=owner; cl_entities[1].msgtime=cl.mtime[0];
        current::collectBrushCandidates(candidates);
        current::indices.clear();
        current::collectBrushes(candidates,glm::vec3{0},128,false);
        const auto& draws=current::brushCasters;
        require(draws.size()==3 && current::indices.size()==24,"solid and two masked batches");
        require(!draws[0].mask && draws[0].count==6,"only solid polygons in opaque pass");
        require(draws[1].mask==textures[0] && draws[1].first==6 && draws[1].count==6,"first texture range");
        require(draws[2].mask==textures[1] && draws[2].first==12 && draws[2].count==12,"repeated texture grouped");
        require(draws[1].e==&cl_entities[1] && draws[2].e==&cl_entities[1],"brush transform retained");
        current::indices.clear();
        current::collectBrushes(candidates,glm::vec3{0},128,false,false);
        require(draws.size()==1 && current::indices.size()==6,"light requested to pass through cutouts");
    }
    current::indices.clear(); current::brushCasters.clear(); cl.worldmodel=&brush;
    nodes[0].numsurfaces=4; nodes[0].firstsurface=0; nodes[0].plane->dist=0;
    nodes[0].children[0]=nodes[0].children[1]=&nodes[30];
    current::collectWorld(nodes,glm::vec3{0},128,fences);
    require(fences.size()==3 && current::indices.size()==6,"world cutouts excluded from solid depth");
    current::appendFences(fences,&brush);
    require(current::brushCasters.size()==2 && !current::brushCasters[0].e &&
            current::brushCasters[1].mask==textures[1] && current::indices.size()==24,"world cutout batches");
    std::puts("PASS alpha-tested world, moving brush and light exclusions");
    std::printf("PASS %zu exact collections, %zu generated indices; ordered caster identities/ranges identical\n",checked,output);
}
'''
scratch = root / 'scratch'
scratch.mkdir(exist_ok=True)
cpp = scratch / 'shadow_casters.cpp'
exe = scratch / 'shadow_casters.exe'
cpp.write_text(body)
subprocess.run([a.compiler, '/nologo', '/std:c++latest', '/O2', '/DNDEBUG', '/DZA_STATIC', '/clang:-fno-exceptions', str(cpp),
               '/I' + str(root/'Quake/vr/external/zancle/include'), '/I' + str(root/'Quake/vr/external'),
               '/Fo' + str(scratch/'shadow_casters.obj'), '/Fe' + str(exe), '/link', 'synchronization.lib', 'winmm.lib',
               str(root/'build/win-release/qvr_zancle.lib')], check=True)  # (the release preset's Zancle: qvr_paths.py bindir release)
subprocess.run([str(exe)], check=True)