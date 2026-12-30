// What lies behind a teleporter shown in this view (vr/vr_portals.cpp VR_PortalFrameData: PortalPlane, PortalMin,
// PortalMax), seen through its aperture from the eye: the view through the gate covers it, but a see-through gate
// surface (vr_teleporter_surface_opacity under 1) writes no depth, and what is drawn after it (Quake's particles, sprites,
// see-through models) showed over it. `pos`: in the world.
// (The alias shaders' frame data has its own names: QVR_BEHIND_SHOWN_GATE_ALIAS.)
bool BehindShownGate(vec3 pos)
{
	vec3 eye = EyePos;
	for (int i = 0; i < 8; ++i)
	{
		if (PortalMin[i].w <= 0.)
			break; // VR_PortalFrameData packs the visible gates first
		float a = dot(eye, PortalPlane[i].xyz) - PortalPlane[i].w;
		float b = dot(pos, PortalPlane[i].xyz) - PortalPlane[i].w;
		if (a <= 0. || b >= 0.)
			continue;
		vec3 c = eye + (pos - eye) * (a / (a - b));
		if (all(greaterThanEqual(c, PortalMin[i].xyz - 1.)) && all(lessThanEqual(c, PortalMax[i].xyz + 1.)))
			return true;
	}
	return false;
}
