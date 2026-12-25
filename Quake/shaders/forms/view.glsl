#pragma once
// A view's block and buffer as a text declares them (set 0). The game's own come with its texts.
QVR_VIEW_BLOCK(QVR_VB_OWN) FormsView
{
    mat4 FormsMatrix;
    vec3 FormsCentre;
    float FormsRadius;
    uvec2 FormsGrid;
    vec4 FormsColors[4];
};

QVR_VIEW_BUFFER(QVR_VS_LIGHTS) FormsLights
{
    float FormsStyles[64];
    vec4 FormsLight[];
};
