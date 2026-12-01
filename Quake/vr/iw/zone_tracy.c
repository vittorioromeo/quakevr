// QVR: the zone's, hunk's and cache's blocks for Tracy's memory view (QVR_TRACY builds).
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

#ifdef QVR_TRACY
// Called only when starting a memory session, before allocator mutation. Physical block sizes include headers.
void Memory_TracySnapshot(void)
{
    zblock_t *b;
    const memblock_t *m;
    for(b = zone_live.next; b != &zone_live; b = b->next)
        VR_TracyAlloc(b + 1, b->size, 0, 0);
    for(m = hunk_top; m; m = m->hprev)
        VR_TracyAlloc(MEMDATA(m), m->size, 1, m->mark + m->size);
    for(m = cache_head.cnext; m && m != &cache_head; m = m->cnext)
        VR_TracyAlloc(MEMDATA(m), m->total, 2, 0);
    VR_TracyPlot("Zone physical bytes", (double) zone_used);
    VR_TracyPlot("Hunk physical bytes", hunk_low_used);
}
#endif

#ifdef QVR_TRACY
void Memory_TracyPlots(void)
{
    VR_TracyPlot("Zone physical bytes", (double) zone_used);
    VR_TracyPlot("Hunk physical bytes", hunk_low_used);
    VR_TracyPlot("Cache physical bytes", (double) cache_used);
}
#endif

#ifdef QVR_TRACY
// Independent live allocator traversal reconciles the event ledger, including reset and hand-over boundaries.
void Memory_TracyValidate(void)
{
    zblock_t *b;
    const memblock_t *m;
    unsigned long long count[3] = {0}, bytes[3] = {0};
    int i;
    for(b = zone_live.next; b != &zone_live; b = b->next)
        { ++count[0]; bytes[0] += b->size; }
    for(m = hunk_top; m; m = m->hprev)
        { ++count[1]; bytes[1] += m->size; }
    for(m = cache_head.cnext; m && m != &cache_head; m = m->cnext)
        { ++count[2]; bytes[2] += m->total; }
    for(i = 0; i < 3; ++i) VR_TracyCheckPool(i, count[i], bytes[i]);
}
#endif
