// Hosted queries for the two-point placement test. The caller supplies its seat and expected endpoints.
const char* ropeTestMap()
{
    return sv.active && progs::fields().rope_end >= 0 ? sv.name : nullptr;
}
bool ropeTestIn(int seat)
{
    return sv.active && progs::loopbackPlayer(seat);
}
void removeTestRope(int seat, int num)
{
    const progs::ServerVm vm;
    hostRemove(progs::loopbackPlayer(seat), num);
}
bool testRopeEnds(int num, bool& pole, glm::vec3& origin, glm::vec3& ropeEnd)
{
    const progs::ServerVm vm;
    if (num <= 0 || num >= sv.qcvm.num_edicts || EDICT_NUM(num)->free)
        return false;
    auto* e = EDICT_NUM(num);
    pole    = !ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole");
    origin  = geom::vec(e->v.origin);
    ropeEnd = progs::fieldVec(e, progs::fields().rope_end);
    return true;
}
bool testRopeGrab(const glm::vec3& point, int num)
{
    const progs::ServerVm vm;
    climbrope::Grab       g;
    return climbrope::findGrab(point, 96.f, g, num) && g.ent == num;
}
int findTestRope(const char* klass, const glm::vec3& top, const glm::vec3& end, int* count)
{
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f     = progs::fields();
    int                        found = 0, n = 0;
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts && f.rope_end >= 0; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), klass) &&
            glm::distance(geom::vec(e->v.origin), top) <= 0.1f && glm::distance(progs::fieldVec(e, f.rope_end), end) <= 0.1f)
        {
            found = found ? found : i;
            n++;
        }
    }
    if (count)
    {
        *count = n;
    }
    return found;
}
