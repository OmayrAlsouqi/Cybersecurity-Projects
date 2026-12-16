import argparse
from datetime import datetime
import nmap
import socket

def validate_port(port) -> None:
    if not 1 <= port <= 65535:
        raise ValueError(f"Port out of range (1-65535): {port}")

def parse_ports(ports_arg):
    raw_items = [item.strip() for item in ports_arg.split(",") if item.strip()]
    if not raw_items:
        raise ValueError("At least one valid port must be provided.")

    try:
        port_list = sorted({int(item) for item in raw_items})
    except ValueError as exc:
        raise ValueError("Ports must be valid integers (e.g., 22,80,443).") from exc

    validate_port(port_list[0])
    validate_port(port_list[-1])
    return port_list

def resolve_hostname(host_ip):
    try:
        hostname, _aliases, _addrs = socket.gethostbyaddr(host_ip)
        return hostname
    except (socket.herror, socket.gaierror, OSError):
        return None

def nmap_scan(host, ports):
    scan_started = datetime.now().astimezone().strftime("%Y-%m-%d %H:%M:%S %z")
    scanner = nmap.PortScanner()

    hostname = resolve_hostname(host)
    target_label = f"{hostname} ({host})" if hostname else host
    print(f"[*] Starting scan for {target_label} at {scan_started}")

    port_spec = ",".join(str(p) for p in ports)
    try:
        scanner.scan(hosts=host, ports=port_spec)
    except nmap.PortScannerError as exc:
        raise SystemExit(f"Nmap scan failed: {exc}") from exc

    if host not in scanner.all_hosts():
        print(f"[-] Host {host} appears down or did not respond.")
        return

    tcp_data = scanner[host].get("tcp", {})
    for port in ports:
        state = tcp_data.get(port, {}).get("state", "unknown")
        service = tcp_data.get(port, {}).get("name", "")
        service_suffix = f" ({service})" if service else ""
        print(f"[+] {port}/tcp {state}{service_suffix}")

    print("[*] Nmap scan complete.")

def main():
    parser = argparse.ArgumentParser(
        description="Scan target TCP ports on a host using Nmap."
    )
    parser.add_argument(
        "host",
        help="Target IPv4 address or hostname (e.g., 127.0.0.1)",
    )
    parser.add_argument(
        "ports",
        help="Comma-separated list of ports to scan (e.g., 22,80,443)",
    )
    
    args = parser.parse_args()

    try:
        ports = parse_ports(args.ports)
    except ValueError as exc:
        raise SystemExit(f"Error: {exc}") from exc

    nmap_scan(args.host, ports)

if __name__ == "__main__":
    main()