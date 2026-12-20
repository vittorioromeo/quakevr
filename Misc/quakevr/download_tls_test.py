"""The engine's downloads (Quake/filelist.c, Download: curl) over TLS, through redirects and gzipped.

    python Misc/quakevr/download_tls_test.py [agent-name] [--online]

Two small servers on 127.0.0.1, one plain and one with a certificate nobody signed (made here with openssl, under
scratch/), and the update check as the transfer (vr_update_url, vr_update_check_now: it prints what each one ended with).
Checked: a redirect is followed; a certificate Windows does not trust is refused, also behind a redirect, and nothing is
asked of that server; a redirect to a local file is refused (HTTP and HTTPS only).
Text is asked for gzipped (vr/iw/filelist_downloadgzip.c) and unpacked; a plain answer is fine; gzip that is cut off,
broken or unpacks to too much, and an encoding nobody asked for, are refused; a .gz or .zip file (by its own address or
behind a redirect) is not asked for gzipped, or not unpacked.
--online: also public sites, for a certificate that is trusted (none can be made here): an https address that redirects
to another answers; certificates out of date, for another host and by an unknown authority are refused. Not in the suites.
Ends on "download_tls_test: N passed, M failed".
"""

import gzip
import http.server
import json
import os
import re
import ssl
import subprocess
import sys
import threading
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import qvrtest  # noqa: E402  (the tests' library: Misc/quakevr/qvrtest.py)

PLAIN, TLS = 8771, 8772
OPENSSL = "C:/Program Files/Git/usr/bin/openssl.exe" if os.name == "nt" else "openssl"
FEED = json.dumps({"schema": 1, "version": "9.8.7", "package": {}, "components": {}}).encode()
ONLINE_GOOD = "https://unpkg.com/lodash/package.json"  # (a small JSON with a "version"; redirects to the versioned address)
# (the same site with a good certificate, and no feed: its refusals are the certificates')
ONLINE_CONTROL = "https://badssl.com/"
ONLINE_BAD = ["https://expired.badssl.com/", "https://wrong.host.badssl.com/", "https://untrusted-root.badssl.com/"]

hits = []
asked = {}  # (the Accept-Encoding each path came with)
GZ = gzip.compress(FEED)
_c = zlib.compressobj(9, zlib.DEFLATED, 31)
BOMB = _c.compress(FEED[:-1] + b" " * (300 << 20)) + _c.flush()  # (300 MB of text in 300 KB)
CHUNKED = "chunked"
# path: (body, its Content-Encoding or None, what else)
BODIES = {"/gz.json": (GZ, "gzip", None), "/gzupper.json": (GZ, "X-GZIP", None), "/gztwo.json": (gzip.compress(FEED[:30]) + gzip.compress(FEED[30:]), "gzip", None),
          "/gzchunks.json": (GZ, "gzip", CHUNKED), "/gzcut.json": (GZ[:-9], "gzip", None), "/gzcuttail.json": (GZ[:-3], "gzip", CHUNKED),
          "/gzcrc.json": (GZ[:-8] + bytes([GZ[-8] ^ 1]) + GZ[-7:], "gzip", None),
          "/gzdata.json": (GZ[:14] + b"\xff" * 12 + GZ[26:], "gzip", None), "/gznot.json": (FEED, "gzip", None),
          "/gzbomb.json": (BOMB, "gzip", None), "/br.json": (FEED, "br", None), "/identity.json": (FEED, "identity", None),
          # (a file's own bytes, plain JSON here so that the update check can say they arrived untouched)
          "/feed.json.gz": (FEED, "gzip", None), "/feed.zip": (FEED, None, None), "/realfile.json.gz": (GZ, "gzip", None)}


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        hits.append((self.server.server_port, self.path))
        to = {"/moved.json": "/feed.json", "/totls.json": f"https://127.0.0.1:{TLS}/feed.json",
              "/tofile.json": "file:///C:/Windows/win.ini", "/togzfile.json": "/feed.json.gz?x=1",
              "/togz.json": "/gz.json", "/fromgz.json": "/feed.json"}.get(self.path)
        asked[self.path] = self.headers.get("Accept-Encoding")
        body, encoding, how = BODIES.get(self.path.split("?")[0], (FEED, None, None))
        self.send_response(302 if to else 200)
        if to:
            self.send_header("Location", to)
        if encoding or self.path == "/fromgz.json":  # (a redirect's own encoding says nothing about its target)
            self.send_header("Content-Encoding", encoding or "gzip")
        if how != CHUNKED:  # (else the end of the connection ends it)
            self.send_header("Content-Length", "0" if to else str(len(body)))
        self.end_headers()
        if to:
            return
        try:
            for i in range(0, len(body), 7 if how == CHUNKED else len(body)):
                self.wfile.write(body[i:i + (7 if how == CHUNKED else len(body))])
                self.wfile.flush()
        except OSError:
            pass  # (the engine stopped it: the bomb)

    def log_message(self, *a):
        pass


class Server(http.server.ThreadingHTTPServer):
    def handle_error(self, request, client_address):
        pass  # (the engine ends the handshake: what is tested)


def main():
    names = [a for a in sys.argv[1:] if not a.startswith("--")]
    name = names[0] if names else os.path.basename(os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..")))
    work = os.path.join(qvrtest.tree(name), "scratch", "download_tls")
    os.makedirs(work, exist_ok=True)
    cert, key = os.path.join(work, "cert.pem"), os.path.join(work, "key.pem")
    subprocess.run([OPENSSL, "req", "-x509", "-newkey", "rsa:2048", "-nodes", "-days", "2", "-subj", "/CN=127.0.0.1",
                    "-addext", "subjectAltName=IP:127.0.0.1", "-keyout", key, "-out", cert],
                   check=True, capture_output=True, env={**os.environ, "MSYS_NO_PATHCONV": "1"})
    plain, tls = Server(("127.0.0.1", PLAIN), Handler), Server(("127.0.0.1", TLS), Handler)
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.load_cert_chain(cert, key)
    tls.socket = ctx.wrap_socket(tls.socket, server_side=True, do_handshake_on_connect=False)
    for s in (plain, tls):
        threading.Thread(target=s.serve_forever, daemon=True).start()

    site = f"http://127.0.0.1:{PLAIN}"
    good = [("a redirect is followed", f"{site}/moved.json", "9\\.8\\.7")]
    good += [(what, site + path, "9\\.8\\.7") for what, path in (
        ("a gzipped answer is unpacked", "/gz.json"), ("... called X-GZIP", "/gzupper.json"),
        ("... in two parts", "/gztwo.json"), ("... a few bytes at a time, its length not said", "/gzchunks.json"),
        ("... behind a redirect", "/togz.json"), ("a plain answer is fine", "/feed.json"),
        ("... also called identity", "/identity.json"), ("... behind a redirect that says gzip", "/fromgz.json"),
        ("a .gz file is left as it is", "/feed.json.gz"), ("... behind a redirect", "/togzfile.json"),
        ("a .zip file is left as it is", "/feed.zip"))]
    bad = [("a certificate nobody signed is refused", f"https://127.0.0.1:{TLS}/feed.json", "certificate"),
           ("... and behind a redirect", f"http://127.0.0.1:{PLAIN}/totls.json", "certificate"),
           ("a redirect to a local file is refused", f"http://127.0.0.1:{PLAIN}/tofile.json", "[Pp]rotocol")]
    bad += [(what, site + path, want) for what, path, want in (
        ("gzip that is cut off is refused", "/gzcut.json", "cut off"),
        ("... in its last bytes, its length not said", "/gzcuttail.json", "cut off"),
        ("gzip whose checksum is wrong is refused", "/gzcrc.json", "gzip data is broken"),
        ("broken gzip is refused", "/gzdata.json", "gzip data is broken"),
        ("text only called gzip is refused", "/gznot.json", "gzip data is broken"),
        ("300 MB in 300 KB of gzip is stopped", "/gzbomb.json", "more than expected"),
        ("an encoding nobody asked for is refused", "/br.json", "not asked for"),
        ("a .gz file that is one is not unpacked", "/realfile.json.gz", "not JSON"))]
    if "--online" in sys.argv:
        good.append(("online: https with a redirect", ONLINE_GOOD, "\\d+\\.\\d+"))
        bad.append(("online: a good certificate there gets through", ONLINE_CONTROL, "not JSON"))
        bad += [(f"online: {u} is refused", u, "SSL") for u in ONLINE_BAD]
    script = []
    for i, (_, url, _) in enumerate(good + bad):
        script += [f"echo download_case {i}", f"vr_update_url {url}", "vr_update_check_now", "vr_waitprint 4000 update check:"]
    script += ["echo download_case end", "wait5", "quit"]
    r = qvrtest.run_sh(name, ["-RealTime", "-Timeout", "240", "-Filter", "^update check|^vr_update|download_case|waitprint|certificate|SSL",
                              "-Script", ";".join(script)])
    text = r if isinstance(r, str) else (getattr(r, "stdout", None) or str(r))
    out = re.sub(r"[ \t]*\r?\n[ \t]*", " ", text)  # (the console's wrapped lines joined)
    print(text.strip())
    passed = failed = 0

    def check(what, ok):
        nonlocal passed, failed
        passed, failed = passed + bool(ok), failed + (not ok)
        print(f"{'PASS' if ok else 'FAIL'}: {what}")

    for i, (what, url, want) in enumerate(good + bad):
        end = str(i + 1) if i + 1 < len(good + bad) else "end"
        m = re.search(rf"download_case {i}\b(.*?)download_case {end}\b", out)
        part = m.group(1) if m else ""
        if i < len(good):
            check(what, re.search(r"update check: latest \"?" + want, part))
        else:
            check(what, "latest" not in part and re.search(r"no answer \(.*" + want, part))
    check("nothing was asked of the untrusted server", not [h for h in hits if h[0] == TLS])
    check("text is asked for gzipped", asked.get("/gz.json") == "gzip" and asked.get("/feed.json") == "gzip")
    files = [asked.get(p, "not fetched") for p in ("/feed.json.gz", "/feed.zip", "/realfile.json.gz")]
    check(f"a .gz or .zip file is not ({files})", files == [None] * 3)
    print(f"download_tls_test: {passed} passed, {failed} failed")
    sys.exit(1 if failed else 0)


main()
