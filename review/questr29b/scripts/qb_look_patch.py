"""questr29b item 1: carvetex's look moved off the world's varyings -- the call's flags name the built-in inside's row
(bits 8-11) in a frame table (CarveLook[8] in the frame data); no `look` in the call data, no flat varying, no vec3
compare. One-off source patch (exact, unique matches), run once."""
import sys

T = "C:/OHWorkspace/qvr-agents/docroll/"


def patch(rel, edits):
    p = T + rel
    src = open(p, encoding="utf-8", newline="").read()
    for old, new in edits:
        n = src.count(old)
        if n != 1:
            print("NO UNIQUE MATCH (%d) in %s: %r" % (n, rel, old[:80]))
            sys.exit(1)
        src = src.replace(old, new)
    open(p, "w", encoding="utf-8", newline="").write(src)
    print("patched", rel, len(edits))


patch("Quake/gl_shaders.h", [
    ('"\tvec4\tlook; // QVR: carvetex (vr/vr_geomod_rock.cpp): x saturation, y colour scale, z colour offset, w uv scale\\n"\\\n', ''),
    ('"\tCF_SPECMAP = 64u // QVR: a specular map (vr/vr_extmaps.cpp; 8 to 32: the liquid\'s kind)\\n"\\\n',
     '"\tCF_SPECMAP = 64u, // QVR: a specular map (vr/vr_extmaps.cpp; 8 to 32: the liquid\'s kind)\\n"\\\n'
     '"\tQVR_CF_LOOK = 0xF00u // QVR: carvetex, a carved inside\'s tuned look: 1 + its row in CarveLook, from bit 8 (0: any other texture)\\n"\\\n'),
    ('"\tout_uv = in_uv.xy * call.look.w; // QVR: carvetex, a carved inside\'s size on the faces (1 any other texture)\\n"\n'
     '"\tout_look = call.look.xyz; // QVR: carvetex\\n"\n',
     '"\tout_uv = in_uv.xy;\\n"\n'
     '"\tif ((call.flags & QVR_CF_LOOK) != 0u) // QVR: carvetex, a carved inside\'s size on the faces\\n"\n'
     '"\t\tout_uv *= CarveLook[((call.flags & QVR_CF_LOOK) >> 8) - 1u].w;\\n"\n'),
    ('// QVR: carvetex -- a carved inside\'s tuned look (vr/vr_geomod_rock.cpp VR_GeomodCallLook): its saturation, then its\n'
     '// contrast about its mean and its brightness as one scale and offset; any other texture\'s call is 1 1 0 (skipped)\n'
     '"\tif (in_look != vec3(1.0, 1.0, 0.0))\\n"\n'
     '"\t\tresult.rgb = max(mix(vec3(dot(result.rgb, vec3(0.299, 0.587, 0.114))), result.rgb, in_look.x) * in_look.y + in_look.z, 0.0);\\n"\n',
     '// QVR: carvetex -- a carved inside\'s tuned look (vr/vr_geomod_rock.cpp VR_GeomodCallLook): its saturation, then its\n'
     '// contrast about its mean and its brightness as one scale and offset. Only a call that names a look pays for it\n'
     '// (questr29b: a flat vec3 varying and its compare on every world fragment were 0.4-0.9 ms of the Quest\'s GPU): its\n'
     '// flags, a varying the shader had, name the look\'s row in the frame data\n'
     '"\tif ((in_flags & QVR_CF_LOOK) != 0u)\\n"\n'
     '"\t{\\n"\n'
     '"\t\tvec3 look = CarveLook[((in_flags & QVR_CF_LOOK) >> 8) - 1u].xyz;\\n"\n'
     '"\t\tresult.rgb = max(mix(vec3(dot(result.rgb, vec3(0.299, 0.587, 0.114))), result.rgb, look.x) * look.y + look.z, 0.0);\\n"\n'
     '"\t}\\n"\n'),
])
