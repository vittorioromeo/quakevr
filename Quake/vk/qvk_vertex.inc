// attributes: location:type@offset. f1-f4 floats, n4 / s4 four bytes 0..1 / -1..1, b4 four bytes and h4 four ushorts as uint, u1 one uint;
// z: (0,0,0,1) for all vertices (a disabled array); "|": the second buffer; "*": it goes on once an instance.
V(NONE,         0,  0, "")                                                    // the full-screen triangle, particles, rain, tubes
V(WORLD,        68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:z 5:z 6:z")          // glvert_t, four enabled attributes
V(WORLD_WIND,   68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36 5:f3@40 6:z")  // (6)
V(WORLD_DECALS, 68, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36 5:f3@40 6:f4@52") // (7)
V(ENVMAP,       68, 8, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 | 4:n4@0 5:n4@4")
V(LIQUID,       40, 0, "0:f3@0 1:f4@12 2:f1@28 3:b4@32 4:f1@36 5:z 6:z")      // MeshVert
V(SHADOW,       68, 0, "0:f3@0")
V(SHADOW_FACES, 68, 4, "1:f3@0 | 0:u1@0 *")
V(IQM,          32, 0, "0:f3@0 1:s4@12 2:f2@16 3:n4@24 4:b4@28")              // iqmvert_t
V(MDL,          8,  0, "0:f2@0")                                              // positions from storage
V(GUI,          20, 0, "0:f2@0 1:f2@8 2:n4@16")
V(POS_UV,       20, 0, "0:f3@0 1:f2@12")                                      // sky box, sprites
V(POS_COLOR,    16, 0, "0:f3@0 1:n4@12")                                      // debug lines
V(POINTS,       0, 16, "| 0:f3@0 1:n4@12 *")                                  // Quake's particles
V(GFX,          40, 0, "0:f3@0 1:f2@12 2:f4@20 3:f1@36")                      // gfx::Vertex
V(WEB,          28, 0, "0:f3@0 1:f2@12 2:n4@20 3:f1@24")
V(CARVED,       56, 0, "0:f3@0 1:f2@12 2:f3@20 3:f3@32 4:f3@44")
V(VEC4,         16, 0, "0:f4@0")                                              // haze
V(VEC4_2,       32, 0, "0:f4@0 1:f4@16")                                      // decal bakes
V(VEC4_3,       48, 0, "0:f4@0 1:f4@16 2:f4@32")                              // bullet trails
V(VEC4_4,       64, 0, "0:f4@0 1:f4@16 2:f4@32 3:f4@48")                      // shafts
V(BLADES,       0, 72, "| 0:f4@0 1:f4@16 2:f4@32 3:f4@48 4:h4@64 *")          // grass, moss: uvec4 in the shader
