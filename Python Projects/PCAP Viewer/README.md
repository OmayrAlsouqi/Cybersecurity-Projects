# PCAP Viewer

A lightweight Python CLI utility that parses a `.pcap` capture file using `dpkt`, extracts source and destination IP addresses (IPv4 and IPv6), and labels each address as `private` or `public`.

## Features
- Parses legacy `.pcap` packet captures via `dpkt.pcap.Reader`
- Supports both IPv4 and IPv6 Ethernet frames (skipping non-IP frames and malformed packets)
- Classifies source and destination IPs as `private` or `public`
- Validates input file paths from the command line

## Setup
```bash
python -m venv .venv
source .venv/bin/activate  # On Windows: .venv\Scripts\activate
pip install -r requirements.txt
```

## Usage
This tool requires command-line arguments to run. Run with `-h` or `--help` to view full usage details.

```bash
python PCAP_Viewer.py path/to/capture.pcap
```

### Arguments
- **Required (positional):**
  - `pcap_file` — Path to the `.pcap` file you want to analyze.
- **Optional:**
  - `-h`, `--help` — Display the help message and exit.

### Example Output
```text
[+] Packet 1: 192.168.1.10 (private) --> 8.8.8.8 (public)
[+] Packet 2: 8.8.8.8 (public) --> 192.168.1.10 (private)
```

## Notes & Scope
- Intended for authorized network analysis, lab exercises, and learning packet parsing.
- Only commit sanitized or synthetic `.pcap` files to your repository—avoid uploading captures containing sensitive payloads, credentials, or real personal/internal network traffic.