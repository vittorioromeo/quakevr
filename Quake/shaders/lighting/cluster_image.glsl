#ifdef GL_ES // ES 3.1 has no rg32ui images: the clusters' texture is rgba32ui there (VR_GLESImageFormat)
#define QVR_CLUSTER_FORMAT rgba32ui
#else
#define QVR_CLUSTER_FORMAT rg32ui
#endif
layout(QVR_CLUSTER_FORMAT, binding=0) uniform LIGHT_CLUSTER_IMAGE_MODE uimage3D LightClusters;
#ifdef QVR_MULTIVIEW // single-pass stereo: the right eye's clusters (vr/vr_stereo_single.cpp)
layout(QVR_CLUSTER_FORMAT, binding=1) uniform LIGHT_CLUSTER_IMAGE_MODE uimage3D LightClustersRight;
#define QVR_LOAD_CLUSTER(c) (QVR_VIEW == 0 ? imageLoad(LightClusters, c) : imageLoad(LightClustersRight, c))
#else
#define QVR_LOAD_CLUSTER(c) imageLoad(LightClusters, c)
#endif
