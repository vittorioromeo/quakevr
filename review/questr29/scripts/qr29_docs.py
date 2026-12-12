"""questr29: the round's section appended to docs/vr-port/ROUND28.md (once: not when its title is already there)."""
T = "C:/OHWorkspace/qvr-agents/docroll"
doc = T + "/docs/vr-port/ROUND28.md"
sec = open(T + "/scratch/qr29_round.md", encoding="utf-8").read()
cur = open(doc, encoding="utf-8", newline="").read()
if "## questr29:" in cur:
    print("already there")
else:
    nl = "\r\n" if "\r\n" in cur else "\n"
    open(doc, "w", encoding="utf-8", newline="").write(cur.rstrip("\r\n") + nl + sec.replace("\n", nl))
    print("appended %d lines" % sec.count("\n"))
