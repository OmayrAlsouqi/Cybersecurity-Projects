import argparse
import dpkt
import ipaddress
from pathlib import Path
import socket

def parse_pcap(pcap_path: Path):
    with pcap_path.open("rb") as pcap_file:
        pcap = dpkt.pcap.Reader(pcap_file)

        for index, (_ts, buf) in enumerate(pcap, start = 1):
            try:
                eth = dpkt.ethernet.Ethernet(buf)
            except (dpkt.dpkt.NeedData, dpkt.dpkt.UnpackError):
                continue

            if isinstance(eth.data, dpkt.ip.IP):
                src = socket.inet_ntop(socket.AF_INET, eth.data.src)
                dst = socket.inet_ntop(socket.AF_INET, eth.data.dst)
            elif isinstance(eth.data, dpkt.ip6.IP6):
                src = socket.inet_ntop(socket.AF_INET6, eth.data.src)
                dst = socket.inet_ntop(socket.AF_INET6, eth.data.dst)
            else:
                continue

            src_scope = "private" if ipaddress.ip_address(src).is_private else "public"
            dst_scope = "private" if ipaddress.ip_address(dst).is_private else "public"
            
            print(f"[+] Packet {index}: {src} ({src_scope}) --> {dst} ({dst_scope})")

def main():
    parser = argparse.ArgumentParser(description="Parses network traffic from a PCAP file.")
    
    parser.add_argument(
        "pcap_file",
        type=Path,
        help="Path to the .pcap file to analyze",
    )
    
    args = parser.parse_args()

    if not args.pcap_file.is_file():
        raise SystemExit(f"Error: File not found: {args.pcap_file}")

    parse_pcap(args.pcap_file)

if __name__ == "__main__":
    main()