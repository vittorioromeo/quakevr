float QVR_ZFixDepth(float z, float w)
{
	return z * (1. - (1./4096.));
}
