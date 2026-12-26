// The lights of the cell c of the view drawn (lighting/clusters.comp): the second eye's cells lie behind the first's.
QVR_VIEW_IMAGE(QVR_VI_CLUSTERS) usampler3D LightClusters;
#define QVR_LOAD_CLUSTER(c) texelFetch(LightClusters, (c) + ivec3(0, 0, QVR_VIEW * LIGHT_TILES_Z), 0)
