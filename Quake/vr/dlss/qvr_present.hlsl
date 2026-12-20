// qvr_present.hlsl -- frame generation's images drawn into the swapchain (vr_d3dbridge.cpp, drawImage): the right way up
// (GL's rows run bottom-up, the swapchain's top-down), and over a generated frame the real frame's HUD: its pixels where
// the backbuffer differs from the HUD-less copy (the 2D pass drew there). Frame generation interpolates the whole image,
// so a moving scene under the status bar, crosshair and messages would smear them; they are the real frame's instead.
// Gain: the inputs' scale undone (HDR output: vr_dlssfg.cpp's inputGain; else 1).
// Compiled into qvr_present_shaders.h by Misc/quakevr/make_present_shaders.py: run it after a change here.

Texture2D<float4> Backbuffer : register(t0);
Texture2D<float4> Hudless : register(t1);
Texture2D<float4> Generated : register(t2);

cbuffer Constants : register(b0)
{
    uint  Height;
    float Gain;
};

float4 mainVS(uint id : SV_VertexID) : SV_Position
{
    return float4(id == 1 ? 3.0 : -1.0, id == 2 ? 3.0 : -1.0, 0.0, 1.0);
}

int3 source(float4 position)
{
    return int3(int(position.x), int(Height) - 1 - int(position.y), 0);
}

float4 realPS(float4 position : SV_Position) : SV_Target
{
    return float4(Backbuffer.Load(source(position)).rgb * Gain, 1.0);
}

float4 generatedPS(float4 position : SV_Position) : SV_Target
{
    const int3   p    = source(position);
    const float3 real = Backbuffer.Load(p).rgb;
    const float3 c    = any(real != Hudless.Load(p).rgb) ? real : Generated.Load(p).rgb;
    return float4(c * Gain, 1.0);
}
