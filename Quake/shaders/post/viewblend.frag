QVR_BLOCK
{
	vec4 Color;
	vec4 Blood; // hit floor, hit horizontal/vertical bias, health pulse
	vec4 BloodViewport; // origin and reciprocal size
	vec4 BloodSize; // independent hit and health coverage, 0..1
};
#include "common/blood.glsl" // damage and low-health peripheral feedback

layout(location=0) out vec4 out_fragcolor;

void main()
{
// blood on the screen (QvrBloodAlpha; was out_fragcolor = Color)
	float blood = QvrBloodAlpha();
	if (blood == 0.0) { out_fragcolor = Color; return; }
	float alpha = 1.0 - (1.0 - blood) * (1.0 - Color.a);
	vec3 rgb = vec3(0.42, 0.008, 0.015) * blood * (1.0 - Color.a) + Color.rgb * Color.a;
	out_fragcolor = vec4(rgb / max(alpha, 0.00001), alpha);
}
