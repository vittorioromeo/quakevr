// Everything of the view, one thing a column of the picture.
QVR_BLOCK
{
    vec4 At;
};
QVR_VIEW_BLOCK(QVR_VB_FRAME) TestBlock0 { vec4 B0[1]; };
QVR_VIEW_BLOCK(QVR_VB_CULL) TestBlock1 { vec4 B1[2]; };
QVR_VIEW_BLOCK(QVR_VB_OWN) TestBlock2 { vec4 B2[3]; };
QVR_VIEW_BLOCK(QVR_VB_RETRO) TestBlock3 { vec4 B3[4]; };
QVR_VIEW_BLOCK(QVR_VB_BOUGHS) TestBlock4 { vec4 B4[5]; };
QVR_VIEW_BLOCK(QVR_VB_WET) TestBlock6 { vec4 B6[7]; };
QVR_VIEW_BLOCK(QVR_VB_TEMPORAL) TestBlock7 { vec4 B7[8]; };
QVR_VIEW_BUFFER(0) TestStorage0 { vec4 S0[]; };
QVR_VIEW_BUFFER(1) TestStorage1 { vec4 S1[]; };
QVR_VIEW_BUFFER(2) TestStorage2 { vec4 S2[]; };
QVR_VIEW_BUFFER(3) TestStorage3 { vec4 S3[]; };
QVR_VIEW_BUFFER(4) TestStorage4 { vec4 S4[]; };
QVR_VIEW_BUFFER(5) TestStorage5 { vec4 S5[]; };
QVR_VIEW_BUFFER(6) TestStorage6 { vec4 S6[]; };
QVR_VIEW_IMAGE(QVR_VI_SHADOWS) sampler2DShadow Image0;
QVR_VIEW_IMAGE(QVR_VI_SHADOWS_STATIC) sampler2DShadow Image1;
QVR_VIEW_IMAGE(QVR_VI_CLUSTERS) usampler3D Image2;
QVR_VIEW_IMAGE(QVR_VI_LIGHTMAP) sampler2D Image3;
QVR_VIEW_IMAGE(QVR_VI_LIGHTDIRS) sampler2D Image4;
QVR_VIEW_IMAGE(QVR_VI_DLIGHTMAP) sampler2D Image5;
QVR_VIEW_IMAGE(QVR_VI_OPAQUE_SCENE) sampler2DArray Image6;
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray Image7;
QVR_VIEW_IMAGE(QVR_VI_LIQUID_VOLUME) sampler3D Image8;
QVR_VIEW_IMAGE(QVR_VI_SUN_VOLUME) sampler3D Image9;
QVR_VIEW_IMAGE(QVR_VI_SUN_DUST) sampler3D Image10;
QVR_VIEW_IMAGE(QVR_VI_DETAIL) sampler2DArray Image11;
QVR_VIEW_IMAGE(QVR_VI_DECAL_ATLAS) sampler2D Image12;
QVR_VIEW_IMAGE(QVR_VI_PERMDECAL_ATLAS) sampler2DArray Image13;
QVR_VIEW_IMAGE(QVR_VI_WOUNDS) sampler2DArray Image14;
QVR_VIEW_IMAGE(QVR_VI_WOUNDS_FINE) sampler2DArray Image15;
QVR_VIEW_IMAGE(QVR_VI_WOUNDS_BLOOD) sampler2DArray Image16;
QVR_VIEW_IMAGE(QVR_VI_ENV_CUBE) samplerCube Image17;
QVR_VIEW_IMAGE(QVR_VI_LIQUID_CUBE) samplerCube Image18;
QVR_VIEW_IMAGE(QVR_VI_PORTALS) sampler2DArray Image19;
QVR_VIEW_IMAGE(QVR_VI_GATE_PICTURE) sampler2D Image20;
QVR_VIEW_IMAGE(QVR_VI_RAIN_MAP) isampler2D Image21;
QVR_VIEW_IMAGE(QVR_VI_BOUGH_MAP) sampler2D Image22;
layout(location = 0) out vec4 out_color;

void main()
{
    vec4 c = vec4(-1.0);
    switch (int(QVR_FRAGCOORD.x))
    {
    case 0: c = B0[0]; break;
    case 1: c = B1[1]; break;
    case 2: c = B2[2]; break;
    case 3: c = B3[3]; break;
    case 4: c = B4[4]; break;
    case 5: c = QvrEyePos[QVR_VIEW]; break;
    case 6: c = B6[6]; break;
    case 7: c = B7[7]; break;
    case 8: c = S0[0]; break;
    case 9: c = S1[0]; break;
    case 10: c = S2[0]; break;
    case 11: c = S3[0]; break;
    case 12: c = S4[0]; break;
    case 13: c = S5[0]; break;
    case 14: c = S6[0]; break;
    case 15: c = QvrViewProj[QVR_VIEW] * vec4(0.0, 0.0, 0.0, 1.0); break;
    case 16: c = vec4(textureLod(Image0, At.xyz, 0.0)); break;
    case 17: c = vec4(textureLod(Image1, At.xyz, 0.0)); break;
    case 18: c = vec4(textureLod(Image2, At.xyz, 0.0)); break;
    case 19: c = textureLod(Image3, At.xy, 0.0); break;
    case 20: c = textureLod(Image4, At.xy, 0.0); break;
    case 21: c = textureLod(Image5, At.xy, 0.0); break;
    case 22: c = textureLod(Image6, At.xyw, 0.0); break;
    case 23: c = textureLod(Image7, At.xyw, 0.0); break;
    case 24: c = textureLod(Image8, At.xyz, 0.0); break;
    case 25: c = textureLod(Image9, At.xyz, 0.0); break;
    case 26: c = textureLod(Image10, At.xyz, 0.0); break;
    case 27: c = textureLod(Image11, At.xyw, 0.0); break;
    case 28: c = textureLod(Image12, At.xy, 0.0); break;
    case 29: c = textureLod(Image13, At.xyw, 0.0); break;
    case 30: c = textureLod(Image14, At.xyw, 0.0); break;
    case 31: c = textureLod(Image15, At.xyw, 0.0); break;
    case 32: c = textureLod(Image16, At.xyw, 0.0); break;
    case 33: c = textureLod(Image17, At.xyz, 0.0); break;
    case 34: c = textureLod(Image18, At.xyz, 0.0); break;
    case 35: c = textureLod(Image19, At.xyw, 0.0); break;
    case 36: c = textureLod(Image20, At.xy, 0.0); break;
    case 37: c = vec4(textureLod(Image21, At.xy, 0.0)); break;
    case 38: c = textureLod(Image22, At.xy, 0.0); break;
    }
    out_color = c;
}
