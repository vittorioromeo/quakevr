// The lights of the cell c of the view drawn (lighting/clusters.comp): the second eye's cells lie behind the first's.
QVR_VIEW_IMAGE(QVR_VI_CLUSTERS) usampler3D LightClusters;
#define QVR_LOAD_CLUSTER(c) texelFetch(LightClusters, (c) + ivec3(0, 0, QVR_VIEW * LIGHT_TILES_Z), 0)

// The same slice for lights and ambient occlusion, including helper invocations at the near plane.
int LightSlice(float depth)
{
    return clamp(int(floor(log2(max(depth, 1e-4)) * ZLogScale + ZLogBias)), 0, LIGHT_TILES_Z - 1);
}
