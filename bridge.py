import json, subprocess
from http.server import HTTPServer, SimpleHTTPRequestHandler

engine = subprocess.Popen(
    ["./source/chess", "--uci"],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    text=True,
    bufsize=1
)

def send(cmd):
    engine.stdin.write(cmd + "\n")
    engine.stdin.flush()

send("uci")
while engine.stdout.readline().strip() != "uciok":
    pass

class BridgeHandler(SimpleHTTPRequestHandler):
    def do_POST(self):
        if self.path != "/move":
            self.send_error(404)
            return
        length = int(self.headers.get("Content-Length", 0))
        data = json.loads(self.rfile.read(length))
        moves = " ".join(data.get("moves", []))

        send(f"position startpos moves {moves}" if moves else "position startpos")
        send("go")

        best = "0000"
        while True:
            line = engine.stdout.readline().strip()
            if line.startswith("bestmove"):
                best = line.split()[1]
                break

        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps({"bestmove": best}).encode())

print("Aria Bridge running at http://localhost:8000/web.html")
HTTPServer(("127.0.0.1", 8000), BridgeHandler).serve_forever()