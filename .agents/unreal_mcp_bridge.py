#!/usr/bin/env python3
"""Stdio-to-Streamable-HTTP bridge for Unreal Engine 5.8 Experimental MCP server.

Works around two UE 5.8 Experimental server quirks:
1. Ignores unsupported client notifications (e.g. notifications/roots/list_changed)
   that UE 5.8 otherwise rejects with HTTP 400 Bad Request.
2. Strips _meta.progressToken on tools/call so UE 5.8 replies with framed
   application/json instead of unchunked keep-alive SSE, and auto-recovers
   the MCP session if Unreal Editor was restarted (HTTP 404).
"""

import json
import sys
import threading
import urllib.error
import urllib.request

SUPPORTED_NOTIFICATIONS = {
    "notifications/initialized",
    "notifications/cancelled",
}


class UnrealMcpBridge:
    def __init__(self, endpoint_url: str) -> None:
        self.endpoint_url = endpoint_url
        self.session_id: str | None = None
        self.protocol_version: str | None = None
        self.last_initialize_msg: dict | None = None
        self.stdout_lock = threading.Lock()
        self.session_lock = threading.Lock()

    def write_stdout(self, payload: dict) -> None:
        line = json.dumps(payload, ensure_ascii=False, separators=(",", ":"))
        with self.stdout_lock:
            sys.stdout.write(line + "\n")
            sys.stdout.flush()

    def _post_json(self, body: dict, include_session: bool = True) -> tuple[int, dict[str, str], bytes]:
        raw = json.dumps(body, ensure_ascii=False).encode("utf-8")
        headers = {
            "Content-Type": "application/json",
            "Accept": "application/json, text/event-stream",
        }
        if include_session:
            with self.session_lock:
                if self.session_id:
                    headers["Mcp-Session-Id"] = self.session_id
                if self.protocol_version:
                    headers["Mcp-Protocol-Version"] = self.protocol_version

        req = urllib.request.Request(self.endpoint_url, data=raw, headers=headers, method="POST")
        try:
            with urllib.request.urlopen(req, timeout=180) as resp:
                resp_headers = {k.lower(): v for k, v in resp.headers.items()}
                return resp.status, resp_headers, resp.read()
        except urllib.error.HTTPError as exc:
            resp_headers = {k.lower(): v for k, v in exc.headers.items()} if exc.headers else {}
            err_body = exc.read() if exc.fp else b""
            return exc.code, resp_headers, err_body

    def _reinitialize_session(self) -> bool:
        if not self.last_initialize_msg:
            return False
        init_copy = dict(self.last_initialize_msg)
        init_copy["id"] = "__bridge_reinit__"
        status, resp_headers, data = self._post_json(init_copy, include_session=False)
        if status != 200 or not data:
            return False
        try:
            parsed = json.loads(data.decode("utf-8"))
        except Exception:
            return False

        new_sid = resp_headers.get("mcp-session-id")
        new_ver = parsed.get("result", {}).get("protocolVersion")
        with self.session_lock:
            if new_sid:
                self.session_id = new_sid
            if new_ver:
                self.protocol_version = new_ver

        self._post_json({"jsonrpc": "2.0", "method": "notifications/initialized"}, include_session=True)
        return True

    def handle_message(self, msg: dict) -> None:
        method = msg.get("method", "")
        has_id = "id" in msg and msg["id"] is not None

        # Swallow client notifications not implemented by UE 5.8 (e.g. notifications/roots/list_changed)
        if not has_id and method not in SUPPORTED_NOTIFICATIONS:
            return

        # Strip progressToken so UE 5.8 uses single application/json response framing
        if method == "tools/call":
            params = msg.get("params")
            if isinstance(params, dict):
                meta = params.get("_meta")
                if isinstance(meta, dict) and "progressToken" in meta:
                    meta = dict(meta)
                    meta.pop("progressToken", None)
                    params = dict(params)
                    if meta:
                        params["_meta"] = meta
                    else:
                        params.pop("_meta", None)
                    msg = dict(msg)
                    msg["params"] = params

        is_init = method == "initialize"
        if is_init:
            self.last_initialize_msg = msg

        try:
            status, resp_headers, data = self._post_json(msg, include_session=not is_init)
            if status == 404 and not is_init and self._reinitialize_session():
                status, resp_headers, data = self._post_json(msg, include_session=True)
        except Exception as exc:
            if has_id:
                self.write_stdout({
                    "jsonrpc": "2.0",
                    "id": msg["id"],
                    "error": {
                        "code": -32000,
                        "message": f"Failed to reach Unreal MCP server at {self.endpoint_url}: {exc}",
                    },
                })
            return

        if is_init:
            new_sid = resp_headers.get("mcp-session-id")
            with self.session_lock:
                if new_sid:
                    self.session_id = new_sid

        if not has_id or status == 202 or not data:
            return

        text = data.decode("utf-8", errors="replace").strip()
        if not text:
            return

        content_type = resp_headers.get("content-type", "")
        if "text/event-stream" in content_type:
            for line in text.splitlines():
                if line.startswith("data:"):
                    json_part = line[5:].strip()
                    if json_part:
                        try:
                            obj = json.loads(json_part)
                            self.write_stdout(obj)
                        except Exception:
                            pass
            return

        try:
            parsed = json.loads(text)
            if is_init and isinstance(parsed, dict):
                ver = parsed.get("result", {}).get("protocolVersion")
                if ver:
                    with self.session_lock:
                        self.protocol_version = ver
            self.write_stdout(parsed)
        except Exception as exc:
            if has_id:
                self.write_stdout({
                    "jsonrpc": "2.0",
                    "id": msg["id"],
                    "error": {
                        "code": -32700,
                        "message": f"Invalid JSON from Unreal MCP server (HTTP {status}): {exc}",
                    },
                })


def main() -> None:
    if hasattr(sys.stdin, "reconfigure"):
        sys.stdin.reconfigure(encoding="utf-8")
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")

    url = sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8000/mcp"
    bridge = UnrealMcpBridge(url)

    active_threads: list[threading.Thread] = []
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        try:
            msg = json.loads(line)
        except Exception:
            continue
        if isinstance(msg, dict):
            active_threads = [t for t in active_threads if t.is_alive()]
            worker = threading.Thread(target=bridge.handle_message, args=(msg,), daemon=True)
            worker.start()
            active_threads.append(worker)

    for worker in active_threads:
        worker.join(timeout=5)


if __name__ == "__main__":
    main()
