"""Local GUI bridge. All text processing and IPC are in linkforge.cpp."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import subprocess
import os

os.chdir(Path(__file__).resolve().parent)
host = '127.0.0.1'
port = 8765
url = f'http://{host}:{port}'

class Window(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path != '/':
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type', 'text/html; charset=utf-8')
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Frame-Options', 'DENY')
        self.end_headers()
        self.wfile.write(Path('index.html').read_bytes())

    def do_POST(self):
        if (self.path != '/run' or self.headers.get('Host') != f'{host}:{port}'
                or self.headers.get('Origin') != url):
            return self.send_error(403)
        size = int(self.headers.get('Content-Length', '0'))
        if not 1 <= size <= 500:
            return self.send_error(400)
        text = self.rfile.read(size)
        if not text.strip() or any(c < 32 or c > 126 for c in text):
            return self.send_error(400)
        self.send_response(200)
        self.send_header('Content-Type', 'text/plain')
        self.end_headers()
        # Text goes to standard input, never into a shell command.
        with subprocess.Popen(['./linkforge'], stdin=subprocess.PIPE,
                              stdout=subprocess.PIPE) as child:
            child.stdin.write(text + b'\n')
            child.stdin.close()
            for line in child.stdout:
                self.wfile.write(line)
                self.wfile.flush()
            if child.wait():
                self.wfile.write(b'error\t0\tLinux process failed. Check the terminal.\n')

if __name__ == '__main__':
    with ThreadingHTTPServer((host, port), Window) as server:
        print('Open', url, 'in your browser. Keep this window open. Ctrl+C stops it.', flush=True)
        cmd = '/mnt/c/Windows/System32/cmd.exe'
        if os.path.exists(cmd):
            try:
                subprocess.Popen([cmd, '/c', 'start', '', url])
            except OSError:
                pass
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            print('Stopped.')
