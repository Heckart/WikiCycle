from http.server import HTTPServer, SimpleHTTPRequestHandler


class TestHTTPRequestHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory="tests/test_infrastructure/serve", **kwargs)

    def translate_path(self, path: str) -> str:
        if path.startswith("/wiki/"):
            path = path[len("/wiki"):]
        else:
            return "/nonexistent"

        return super().translate_path(path)


server = HTTPServer(("127.0.0.1", 8080), TestHTTPRequestHandler)
print("HTTP server listening on port 8080", flush=True)
server.serve_forever()
