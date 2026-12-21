"""
server.py —— 把 C 程式包成網頁(老師提供,同學不需修改)
網頁表單送出的文字 -> 當作 ./grade_app 的標準輸入 -> 把標準輸出顯示在網頁上。
只用 Python 標準函式庫,不需安裝任何套件。
"""
import html
import os
import subprocess
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs

APP = os.path.join(os.path.dirname(os.path.abspath(__file__)), "grade_app")
MAX_INPUT = 4096

PAGE = """<!DOCTYPE html>
<html lang="zh-Hant"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>成績分析器(C 語言)</title>
<style>
 body{{font-family:system-ui,"Noto Sans TC",sans-serif;max-width:720px;margin:2rem auto;padding:0 1rem;color:#222}}
 textarea{{width:100%;height:5rem;font:1rem monospace;box-sizing:border-box}}
 button{{font-size:1rem;padding:.4rem 1.2rem;margin-top:.5rem}}
 pre{{background:#f4f4f4;padding:1rem;border-radius:6px;overflow-x:auto}}
 small{{color:#666}}
</style></head><body>
<h1>成績分析器</h1>
<p><small>後端是用 C 語言寫的 <code>grade_app</code>,本頁只負責把輸入送給它。</small></p>
<form method="post" action="/">
 <label>輸入:人數 n,接著 n 個分數(空白或換行分隔)</label>
 <textarea name="data">{data}</textarea>
 <button type="submit">執行</button>
</form>
{result}
</body></html>"""


def run_app(data: str) -> str:
    try:
        p = subprocess.run([APP], input=data, capture_output=True,
                           text=True, timeout=2)
        out = p.stdout + p.stderr
        if p.returncode not in (0, 1):
            out += f"\n(程式異常結束,回傳碼 {p.returncode})"
        return out
    except subprocess.TimeoutExpired:
        return "執行超過 2 秒被中止 —— 檢查是不是有無窮迴圈?"


class Handler(BaseHTTPRequestHandler):
    def _send(self, body: str, code: int = 200):
        raw = body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)

    def do_GET(self):
        if self.path == "/healthz":
            return self._send("ok")
        self._send(PAGE.format(data="5 78 92 55 61 88", result=""))

    def do_POST(self):
        length = min(int(self.headers.get("Content-Length", 0)), MAX_INPUT)
        form = parse_qs(self.rfile.read(length).decode("utf-8", "replace"))
        data = form.get("data", [""])[0][:MAX_INPUT]
        out = run_app(data + "\n")
        result = f"<h2>執行結果</h2><pre>{html.escape(out)}</pre>"
        self._send(PAGE.format(data=html.escape(data), result=result))


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "10000"))
    print(f"Listening on http://0.0.0.0:{port}")
    ThreadingHTTPServer(("0.0.0.0", port), Handler).serve_forever()
