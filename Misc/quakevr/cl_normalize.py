"""cl_normalize.py: put a checklist line's markup in the one canonical place.

A checklist item line is `<Prefix:> <text> {tags:a,b} {test:<id>}`: the two markers last, the tags first, the test id
one word with no extension. A worker's cl_lines line sometimes carried them right after the prefix
(`VR: {tags:vr} {test:e1m1} text`), where the menu's parser (Quake/vr/vr_checklist.cpp, withoutTag) does not look: the
line showed as text and no tag or Test button applied. normalize_line() finds both markers anywhere in the line and
moves them to the end. The same helper is copied in qvr-kit/scratch/cl_ship_insert.py (it has no access to this tree).
"""


def _take(s, key):
    """(s without the first `{key:...}` marker, the marker's content or None)."""
    a = s.find("{" + key + ":")
    if a < 0:
        return s, None
    b = s.find("}", a)
    if b < 0:
        return s, None
    inner = s[a + len(key) + 2:b].strip()
    return (s[:a].rstrip() + " " + s[b + 1:].lstrip()).strip(), inner


def normalize_line(line):
    s = line.strip()
    s, tags = _take(s, "tags")
    s, test = _take(s, "test")
    if test is not None:
        test = test.split()[0] if test.split() else ""
        if test.endswith(".sh"):
            test = test[:-3]
    out = s
    if tags is not None:
        out += " {tags:" + ",".join(t.strip() for t in tags.split(",") if t.strip()) + "}"
    if test:
        out += " {test:" + test + "}"
    return out
