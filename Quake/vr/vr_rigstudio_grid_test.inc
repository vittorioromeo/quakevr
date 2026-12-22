// Included by vr_rigstudio_qol.cpp inside its private namespace.
// ---- vr_rigstudio_test_grid (rigposes): the Compare grid's and a scan's humanoids gone by every way out ----

void gtCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_grid: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    q.gt.c.check(ok);
}

void gtEnd()
{
    q.gt.phase = -1;
    q.gt.c.verdict("rigstudio_grid");
}

// The grid standing: its humanoids spawned and told (each its note).
[[nodiscard]] bool gridUp()
{
    int fresh = 0;
    for (int i = 0; i < q.gridCount; i++)
    {
        fresh += q.g[i].kind >= 0 && q.g[i].noteFrame >= 0 && host_framecount - q.g[i].noteFrame <= 5 ? 1 : 0;
    }
    return q.gridCount > 0 && fresh == q.gridCount;
}

void gridTestTick()
{
    GridTest& t = q.gt;
    if (t.phase < 0)
    {
        return;
    }
    const auto timedOut = [&](const char* what)
    {
        if (++t.wait > 1500)
        {
            gtCheck(what, false, "never happened");
            gtEnd();
        }
    };
    const auto next = [&]
    {
        t.wait = 0;
        t.phase++;
    };
    const auto gone = [&](const char* what)
    {
        int       strays = 0;
        const int n      = countStandIns(&strays);
        gtCheck(what,
                n == t.base && strays == 0 && q.gridCount == 0,
                va("%d stand-ins (%d before), %d strays, grid %d", n, t.base, strays, q.gridCount));
    };
    int strays = 0;
    switch (t.phase)
    {
        case 0: // the subject alone
            if (!st.open || !noteFresh() || st.subjKind < 0)
            {
                timedOut("the subject staged");
                return;
            }
            q.grid = false;
            next();
            return;
        case 1:
            if (q.gridCount > 0)
            {
                timedOut("no grid at first");
                return;
            }
            t.base = countStandIns(&strays);
            gtCheck("the subject alone", t.base == 1 && strays == 0, va("%d stand-ins, %d strays", t.base, strays));
            scanStart(st.subjClass); // (Scan This Class, run to its end)
            next();
            return;
        case 2:
            if (q.scanning && !gridUp())
            {
                timedOut("the scan's grid");
                return;
            }
            gtCheck("a scan's humanoids stand",
                    countStandIns(nullptr) > t.base || !q.scanning,
                    va("%d stand-ins", countStandIns(nullptr)));
            next();
            return;
        case 3:
            if (q.scanning || q.gridCount > 0)
            {
                timedOut("the scan's end");
                return;
            }
            gone("a scan ended: none left");
            scanStart(-1, true); // (Scan This Humanoid, cancelled)
            next();
            return;
        case 4:
            if (!gridUp())
            {
                timedOut("the humanoid scan's grid");
                return;
            }
            gtCheck("Scan This Humanoid: one of its kind",
                    q.gridCount == 1 && q.g[0].kind == st.subjKind,
                    va("%d in the grid, kind %d (the subject's %d)", q.gridCount, q.g[0].kind, st.subjKind));
            scanEnd(true);
            next();
            return;
        case 5:
            if (q.gridCount > 0)
            {
                timedOut("the cancelled scan's grid gone");
                return;
            }
            gone("a scan cancelled: none left");
            q.showCompare = true; // (the Compare window's grid, then the window closed)
            q.compareOpen = true;
            q.grid        = true;
            next();
            return;
        case 6:
            if (!gridUp())
            {
                timedOut("the Compare grid");
                return;
            }
            gtCheck("the Compare grid stands",
                    countStandIns(nullptr) == t.base + q.gridCount,
                    va("%d stand-ins", countStandIns(nullptr)));
            Cbuf_AddText("save rigstudio_gridtest\n"); // (a save with the grid up: none of it in the save)
            next();
            return;
        case 7:
            if (++t.wait < 30 || !gridUp())
            {
                timedOut("the grid back after the save");
                return;
            }
            gtCheck("the grid stands again after a save",
                    countStandIns(&strays) == t.base + q.gridCount && strays == 0,
                    va("%d stand-ins, %d strays", countStandIns(nullptr), strays));
            q.showCompare = false;
            compareWindow();
            next();
            return;
        case 8:
            if (q.gridCount > 0)
            {
                timedOut("the closed Compare window's grid gone");
                return;
            }
            gone("the Compare window closed: none left");
            q.grid = true;
            next();
            return;
        case 9:
            if (!gridUp())
            {
                timedOut("the grid before the load");
                return;
            }
            Cbuf_AddText("load rigstudio_gridtest\n"); // (the save loaded, the studio open: its saved subject a stray)
            t.swept = 0;
            next();
            return;
        case 10:
            if (++t.wait < 60 || !noteFresh())
            {
                timedOut("the subject staged again after the load");
                return;
            }
            gone("a save loaded: the new subject alone");
            gtCheck("the save held the old subject only (none of the grid)",
                    t.swept == 1,
                    va("%d swept after the load", t.swept));
            gtCheck("a save loaded: the grid off", !q.grid && !q.scanning, q.grid ? "still on" : "off");
            q.grid = true;
            next();
            return;
        case 11:
            if (!gridUp())
            {
                timedOut("the grid before the map change");
                return;
            }
            Cbuf_AddText(va("map %s\n", Cmd_Quote(svstatus::local().mapOr(""))));
            next();
            return;
        case 12:
            if (++t.wait < 60 || !noteFresh())
            {
                timedOut("the subject staged again after the map change");
                return;
            }
            gone("the map changed: the new subject alone");
            q.grid = true;
            next();
            return;
        case 13:
            if (!gridUp())
            {
                timedOut("the grid before the studio closes");
                return;
            }
            Cbuf_AddText("vr_rigstudio_close\n");
            next();
            return;
        case 14:
            if (st.open)
            {
                timedOut("the studio closed");
                return;
            }
            t.base = 0;
            gone("the studio closed: none left");
            gtEnd();
            return;
        default:
            gtEnd();
            return;
    }
}

void gridTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_grid: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.gt       = GridTest{};
    q.gt.phase = 0;
}
