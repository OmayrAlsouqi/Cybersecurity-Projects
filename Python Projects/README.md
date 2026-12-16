# Python Cybersecurity & Utility Scripts
A collection of Python CLI utilities built for authorized security auditing, network analysis, web testing, and Windows forensics. Each project lives in its own folder with dedicated documentation and (where needed) its own `requirements.txt`.

## Projects Overview

| Project | Description | Dependencies | Platform |
| :--- | :--- | :--- | :--- |
| [`pcap_viewer/`](./pcap_viewer) | Parses `.pcap` captures, extracts IPv4/IPv6 source and destination addresses, and classifies them as `private` or `public`. | `dpkt` | Cross-platform |
| [`password_cracker/`](./password_cracker) | Dictionary-based wordlist checker for password-protected `.zip` archives with dynamic progress logging. | Standard library only | Cross-platform |
| [`port_scanner/`](./port_scanner) | Wraps `python-nmap` to run batched TCP port scans with reverse DNS lookup and service reporting. | `python-nmap` + system `nmap` binary | Cross-platform |
| [`recyclebin_viewer/`](./recyclebin_viewer) | Enumerates `C:\$Recycle.Bin` SID folders and resolves usernames via the Windows Registry (`ProfileList`). | Standard library only (`winreg`) | Windows only |
| [`http_client_tool/`](./http_client_tool) | Unified HTTP client for fetching pages, testing custom `User-Agent` headers, and routing through HTTP/HTTPS proxies. | `requests` | Cross-platform |

## General Setup

1. Ensure **Python 3** is installed (`python --version`).
2. Navigate to the project folder you want to run.
3. For projects with a `requirements.txt`, create and activate a virtual environment:
   ```bash
   python -m venv .venv
   source .venv/bin/activate  # On Windows: .venv\Scripts\activate
   pip install -r requirements.txt
   ```
4. Check individual project `README.md` files for required positional arguments, optional flags, and usage examples. Most tools support `-h` or `--help` via `argparse`.

## Prerequisites & Notes
- **`port_scanner`:** Requires the **Nmap** binary installed and available in your system `PATH`.
- **`recyclebin_viewer`:** Windows-only (`winreg` / `C:\$Recycle.Bin`). Viewing other users' Recycle Bins typically requires Administrator privileges.
- **Sample Data:** Avoid committing sensitive captures, real credentials, or large wordlists (e.g., `rockyou.txt`)—use synthetic test files inside `samples/` directories.

## Authorized Use Disclaimer
All scripts in this repository are intended strictly for educational purposes, lab environments, and authorized testing on systems, networks, and files you own or have explicit permission to assess.