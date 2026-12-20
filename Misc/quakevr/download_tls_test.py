"""The engine's downloads (Quake/filelist.c, Download: curl) over TLS and through redirects.

    python Misc/quakevr/download_tls_test.py [agent-name] [--online]

Two small servers on 127.0.0.1, one plain and one with a certificate nobody signed (made here with openssl, under
scratch/), and the update check as the transfer (vr_update_url, vr_update_check_now: it prints what each one ended with).
Checked: a redirect is followed; a certificate Windows does not trust is refused, also behind a redirect, and nothing is
asked of that server; a redirect to a local file is refused (HTTP and HTTPS only).
--online: also public sites, for a certificate that is trusted (none can be made here): an https address that redirects
to another answers; certificates out of date, for another host and by an unknown authority are refused. Not in the suites.
Ends on "download_tls_test: N passed, M failed".
"""

import http.server
import json
import os
import re
import ssl
import subprocess
import sys
import threading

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


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        hits.append((self.server.server_port, self.path))
        to = {"/moved.json": "/feed.json", "/totls.json": f"https://127.0.0.1:{TLS}/feed.json",
              "/tofile.json": "file:///C:/Windows/win.ini"}.get(self.path)
        self.send_response(302 if to else 200)
        if to:
            self.send_header("Location", to)
        self.send_header("Content-Length", "0" if to else str(len(FEED)))
        self.end_headers()
        if not to:
            self.wfile.write(FEED)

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

    good = [("a redirect is followed", f"http://127.0.0.1:{PLAIN}/moved.json", "9\\.8\\.7")]
    bad = [("a certificate nobody signed is refused", f"https://127.0.0.1:{TLS}/feed.json", "certificate"),
           ("... and behind a redirect", f"http://127.0.0.1:{PLAIN}/totls.json", "certificate"),
           ("a redirect to a local file is refused", f"http://127.0.0.1:{PLAIN}/tofile.json", "[Pp]rotocol")]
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
    print(f"download_tls_test: {passed} passed, {failed} failed")
    sys.exit(1 if failed else 0)


main()
