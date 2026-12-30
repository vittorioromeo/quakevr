// Match Place in vr_oneusescreen.cpp. Both the scene and the motion pass
// must round the local coordinates the same way before projection.
vec3 Placed(mat4 model, vec3 point)
{
    precise vec3 p = (model[0].xyz * point.x + model[1].xyz * point.y) + model[2].xyz * point.z + model[3].xyz;
    return p;
}
