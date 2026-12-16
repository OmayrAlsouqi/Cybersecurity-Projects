# Port Scanner
A Python CLI utility that wraps `python-nmap` to scan specified TCP ports on a target host, resolve reverse DNS hostnames when available, and report port states along with detected service names.

## Features
- Accepts target host and comma-separated ports as required positional CLI arguments
- Validates port values against the standard `1–65535` range before scanning
- Performs reverse DNS lookup (`socket.gethostbyaddr`) when possible
- Executes a single batched Nmap scan rather than scanning ports one by one
- Displays timestamps, host responsiveness checks, port states, and service names

## Prerequisites
- **Python 3**
- **Nmap binary** installed on your system and available in your `PATH`:
  - **Linux (Debian/Ubuntu):** `sudo apt install nmap`
  - **macOS (Homebrew):** `brew install nmap`
  - **Windows:** Download and install from [nmap.org](https://nmap.org/download.html)

## Setup
```bash
python -m venv .venv
source .venv/bin/activate  # On Windows: .venv\Scripts\activate
pip install -r requirements.txt
```

## Usage
This tool requires command-line arguments to run. Run with `-h` or `--help` to view full usage details.

```bash
python port_scanner.py 127.0.0.1 22,80,443
```

### Arguments
- **Required (positional):**
  - `host` — Target IPv4 address or hostname (e.g., `127.0.0.1`).
  - `ports` — Comma-separated list of ports to scan (e.g., `22,80,443`).
- **Optional:**
  - `-h`, `--help` — Display the help message and exit.

### Example Output
```text
[*] Starting scan for localhost (127.0.0.1) at 2026-12-16 16:40:00 -0500
[+] 22/tcp open (ssh)
[+] 80/tcp closed (http)
[+] 443/tcp closed (https)
[*] Nmap scan complete.
```

## Notes & Scope
- Intended strictly for authorized network auditing, lab environments, and systems you own or have explicit permission to scan (e.g., `127.0.0.1` or `scanme.nmap.org`).
- Verify your installed `python-nmap` version in your virtual environment with `pip show python-nmap`.