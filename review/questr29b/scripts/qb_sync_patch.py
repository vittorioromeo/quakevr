"""questr29b item 0: quest_data_sync.py made to push files whose folder the headset lacks (the folders created,
readable by the game, recorded, and moved to the park folder as a whole by restore). Edits the kit file in place
(its .bak copy was made first). Each replacement must match exactly once."""
import sys

P = "C:/OHWorkspace/qvr-kit/scratch/quest_data_sync.py"
src = open(P, encoding="utf-8").read()

EDITS = [
    # the header
    ("A file goes when it differs by MD5 or is missing in a folder the headset has; every replaced file is backed up first.\n",
     "A file goes when it differs by MD5 or is missing; every replaced file is backed up first. A folder the headset lacks\n"
     "is made (and made readable: a folder made by adb's shell is 770, which the game cannot read) and restore moves it to\n"
     "the park folder as a whole. (Until 2026-12-12 a file in such a folder was skipped without a word: sound/vr/drill,\n"
     "grass, ambient, xr_layers... never reached the headset.)\n"),
    ("  plan     the tree's tracked quakevr/ files vs the headset's md5 -> <backup>/sync_plan.tsv (changed / missing)\n",
     "  plan     the tree's tracked quakevr/ files vs the headset's md5 -> <backup>/sync_plan.tsv (changed / missing /\n"
     "           newdir: missing in a folder the headset lacks)\n"),
    ("  restore  the backed-up files put back; the files that were missing moved to <park>/data_<push time>/<rel>; the\n",
     "  restore  the backed-up files put back; the files that were missing moved to <park>/data_<push time>/<rel> (a\n"
     "           folder the push made: the folder itself, whole); the\n"),
    ("  verify   the planned files' md5 on the headset vs the tree (after push) or vs before (after restore); the\n"
     "           cache's index.txt md5 vs the tree's and his\n",
     "  verify   the planned files' md5 on the headset vs the tree (after push) or vs before (after restore); the\n"
     "           cache's index.txt md5 vs the tree's and his; after a push also EVERY tracked file's md5 vs the tree\n"
     "           (\"all N tracked files present\" or the count and first names of what is not)\n"),
    # helpers
    ("def mv(src, dst):\n",
     "def remote_dirs():\n"
     "    \"\"\"The headset's folders under quakevr/, relative to the app's files folder.\"\"\"\n"
     "    return set(l.strip()[len(DEV) + 1:] for l in sh(f\"find {DEV}/quakevr -type d\").splitlines()\n"
     "               if l.strip().startswith(DEV + \"/\"))\n"
     "\n"
     "\n"
     "def make_dir(rel, have):\n"
     "    \"\"\"The folder rel made on the headset with every level it lacks (each 777: the game must read it); have is\n"
     "    updated. Returns the top-most level made (\"\" when rel was there, None when it could not be made).\"\"\"\n"
     "    parts = rel.split(\"/\")\n"
     "    new = [\"/\".join(parts[:i]) for i in range(1, len(parts) + 1) if \"/\".join(parts[:i]) not in have]\n"
     "    if not new:\n"
     "        return \"\"\n"
     "    out = sh(f\"mkdir -p '{DEV}/{rel}' && chmod 777 \" + \" \".join(f\"'{DEV}/{d}'\" for d in new)\n"
     "             + f\" && [ -d '{DEV}/{rel}' ] && echo MKDIR_OK\")\n"
     "    if \"MKDIR_OK\" not in out:\n"
     "        return None\n"
     "    have.update(new)\n"
     "    return new[0]\n"
     "\n"
     "\n"
     "def mv(src, dst):\n"),
    # plan
    ("    dirs = set(l.strip()[len(DEV) + 1:] for l in sh(f\"find {DEV}/quakevr -type d\").splitlines()\n"
     "               if l.strip().startswith(DEV + \"/\"))\n"
     "    rem = remote_data_md5(rels)\n",
     "    dirs = remote_dirs()\n"
     "    rem = remote_data_md5(rels)\n"),
    ("        elif os.path.dirname(r) in dirs:\n"
     "            out.append((\"missing\", r, \"-\", loc))\n",
     "        else:\n"
     "            out.append((\"missing\" if os.path.dirname(r) in dirs else \"newdir\", r, \"-\", loc))\n"),
    ("    print(f\"plan: {len(rels)} tracked, {len(rem)} on the headset, {ch} changed, {len(out) - ch} missing; \"\n"
     "          f\"the headset's cache_shipped index {index_md5(CS)[:8]}\")\n",
     "    nd = [x[1] for x in out if x[0] == \"newdir\"]\n"
     "    print(f\"plan: {len(rels)} tracked, {len(rem)} on the headset, {ch} changed, {len(out) - ch} missing \"\n"
     "          f\"({len(nd)} of them in {len(set(os.path.dirname(r) for r in nd))} folders the headset lacks); \"\n"
     "          f\"the headset's cache_shipped index {index_md5(CS)[:8]}\")\n"),
    # push
    ("    pushed = []\n"
     "    ok = bad = 0\n"
     "    for kind, rel, rem, loc in rows():\n",
     "    pushed = []\n"
     "    newdirs = []  # (the top-most folder of each chain of folders made here: restore parks it whole)\n"
     "    have = remote_dirs()\n"
     "    ok = bad = 0\n"
     "    for kind, rel, rem, loc in rows():\n"
     "        if os.path.dirname(rel) not in have:\n"
     "            top = make_dir(os.path.dirname(rel), have)\n"
     "            if top is None:\n"
     "                print(\"mkdir FAILED, not pushed:\", rel)\n"
     "                bad += 1\n"
     "                continue\n"
     "            newdirs.append(top)\n"),
    ("    st.update(phase=\"pushed\", pushed=pushed, stamp=stamp, cache={\"action\": \"none\"})\n"
     "    save_state(st)  # (saved before the cache step: a failure there still restores the data)\n"
     "    print(f\"push: {ok} pushed, {bad} failed\")\n",
     "    st.update(phase=\"pushed\", pushed=pushed, newdirs=newdirs, stamp=stamp, cache={\"action\": \"none\"})\n"
     "    save_state(st)  # (saved before the cache step: a failure there still restores the data)\n"
     "    print(f\"push: {ok} pushed, {bad} failed; {len(newdirs)} folders made: {' '.join(newdirs)[:300]}\")\n"),
    # restore
    ("    pushed = set(st.get(\"pushed\", []))\n"
     "    ok = bad = parked = 0\n"
     "    for kind, rel, rem, loc in rows():\n"
     "        if rel not in pushed:\n"
     "            continue\n",
     "    pushed = set(st.get(\"pushed\", []))\n"
     "    newdirs = st.get(\"newdirs\", [])\n"
     "    ok = bad = parked = 0\n"
     "    for top in newdirs:  # (a folder the push made goes to the park folder whole, with all that is in it)\n"
     "        if exists(f\"{DEV}/{top}\") and not mv(f\"{DEV}/{top}\", f\"{A.park}/data_{st['stamp']}/{top}\"):\n"
     "            bad += 1\n"
     "            print(\"park FAILED (folder):\", top)\n"
     "    for kind, rel, rem, loc in rows():\n"
     "        if rel not in pushed:\n"
     "            continue\n"
     "        if any(rel.startswith(top + \"/\") for top in newdirs):\n"
     "            parked += 1\n"
     "            continue\n"),
    # verify
    ("    before = sum(1 for r in rs if (r[0] == \"changed\" and rem.get(r[1]) == r[2]) or (r[0] == \"missing\" and r[1] not in rem))\n",
     "    before = sum(1 for r in rs if (r[0] == \"changed\" and rem.get(r[1]) == r[2]) or (r[0] != \"changed\" and r[1] not in rem))\n"),
    ("    print(line)\n"
     "\n"
     "\n"
     "def status():\n",
     "    print(line)\n"
     "    if st[\"phase\"] == \"pushed\":  # (the whole of the tree's data, not only what was planned)\n"
     "        rels = tracked()\n"
     "        allrem = remote_data_md5(rels)\n"
     "        absent = [r for r in rels if r not in allrem]\n"
     "        differ = [r for r in rels if r in allrem and allrem[r] != md5(os.path.join(A.tree, r))]\n"
     "        if not absent and not differ:\n"
     "            print(f\"verify: all {len(rels)} tracked files present on the headset and equal to the tree's\")\n"
     "        else:\n"
     "            print(f\"verify: FAILED of {len(rels)} tracked files {len(absent)} are not on the headset, {len(differ)} differ: \"\n"
     "                  + \" \".join((absent + differ)[:8]))\n"
     "\n"
     "\n"
     "def status():\n"),
]

for old, new in EDITS:
    n = src.count(old)
    if n != 1:
        print("NO UNIQUE MATCH (%d): %r" % (n, old[:70]))
        sys.exit(1)
    src = src.replace(old, new)
open(P, "w", encoding="utf-8", newline="\n").write(src)
print("patched", len(EDITS), "edits")
