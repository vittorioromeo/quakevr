float QVR_ZFixDepth(float z, float w)
{
#if REVERSED_Z
	return z * (1. - (1./4096.));
#else
	return mix(z, w, (1./4096.));
#endif
}
