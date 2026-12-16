import argparse
import math
from pathlib import Path
import zipfile

def crack_zip(zip_path: Path, wordlist_path: Path, output_dir: Path):    
    output_dir.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(zip_path, "r") as zf, wordlist_path.open("rb") as wordlist:        
        list_length = sum(1 for line in wordlist)
        
        if list_length > 0:
            attempt_log = max(0, int(math.log10(list_length)) - 1)
            attempt_checkpoint = pow(10, attempt_log)
            wordlist.seek(0)
        else:
            print("Wordlist is empty")
            return
        
        for attempt, raw_line in enumerate(wordlist, start=1):
            candidate = raw_line.rstrip(b"\r\n")
            if not candidate:
                continue
            
            if attempt % attempt_checkpoint == 0:
                print(f"[*] Tested {attempt}/{list_length} passwords")
                
            try:
                zf.extractall(path=output_dir, pwd=candidate)
                return candidate.decode("utf-8", errors="replace")
            except (RuntimeError, zipfile.BadZipFile, OSError):
                continue
    return None

def main():
    parser = argparse.ArgumentParser(description="Test candidate passwords from a wordlist against a ZIP archive.")
    
    parser.add_argument("zip_file", type=Path, help="Path to target .zip file")
    parser.add_argument("wordlist", type=Path, help="Path to wordlist file")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=Path("extracted_text"),
        help="Directory for extracted files (default: extracted_text)",
    )
    args = parser.parse_args()

    if not args.zip_file.is_file():
        raise SystemExit(f"Error: ZIP file not found: {args.zip_file}")
    if not args.wordlist.is_file():
        raise SystemExit(f"Error: Wordlist not found: {args.wordlist}")

    found_password = crack_zip(args.zip_file, args.wordlist, args.output)
    if found_password is not None:
        print(f"[+] Password found: {found_password}")
        print(f"[+] Extracted contents to: {args.output.resolve()}")
    else:
        print("[-] Password not found in wordlist.")

if __name__ == "__main__":
    main()