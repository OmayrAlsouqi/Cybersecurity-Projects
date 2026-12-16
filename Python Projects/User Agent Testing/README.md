# HTTP Client Tool
A unified Python CLI utility built on `requests` that combines page viewing, custom `User-Agent` testing, and HTTP/HTTPS proxy testing into a single command-line tool.

## Features
- Fetches and prints decoded page source from any target URL
- Supports custom `User-Agent` request headers via `-u` / `--user-agent`
- Configures HTTP/HTTPS proxies directly via `requests` using `-p` / `--proxy`
- Includes request timeout handling and clean error reporting for HTTP 4xx/5xx and connection failures

## Setup
```bash
python -m venv .venv
source .venv/bin/activate  # On Windows: .venv\Scripts\activate
pip install -r requirements.txt
```

## Usage
This tool requires a target URL as a positional command-line argument. Run with `-h` or `--help` to view all options.

### Basic Page Fetch
```bash
python http_client.py https://example.com
```

### Custom User-Agent Test
```bash
python http_client.py https://httpbin.org/user-agent -u "Mozilla/5.0 (CustomClient/1.0)"
```

### Proxy Test
```bash
python http_client.py https://httpbin.org/ip -p http://127.0.0.1:8080
```

### Arguments
- **Required (positional):**
  - `url` — Target URL to fetch (e.g., `https://httpbin.org/ip`).
- **Optional:**
  - `-u`, `--user-agent` — Custom `User-Agent` header string.
  - `-p`, `--proxy` — HTTP/HTTPS proxy URL (e.g., `http://127.0.0.1:8080`).
  - `-t`, `--timeout` — Request timeout in seconds (default: `10.0`).
  - `-h`, `--help` — Display the help message and exit.

## Notes & Scope
- Intended strictly for authorized web testing, HTTP header/proxy debugging, and educational exercises.
- Verify your installed `requests` version in your virtual environment with `pip show requests`.