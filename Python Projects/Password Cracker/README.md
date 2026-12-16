# ZIP Cracker

A Python CLI utility that tests candidate passwords from a wordlist against a password-protected ZIP archive and extracts its contents if a match is found.

## Features
- Accepts target `.zip` archive, wordlist file, and optional output directory via command-line arguments
- Handles empty wordlists gracefully and scales progress-reporting intervals dynamically based on wordlist size
- Validates input file existence and catches extraction/archive errors cleanly without crashing on failed guesses
- Uses the Python standard library only (no third-party dependencies required)

## Setup
No external packages are required. Ensure Python 3 is installed, then run the script from your project directory:

```bash
python --version
```

## Usage
This tool requires command-line arguments to run. Run with `-h` or `--help` to view full usage details.

```bash
python PasswordCracker.py path/to/archive.zip path/to/wordlist.txt -o extracted_files
```

### Arguments
- **Required (positional):**
  - `zip_file` — Path to the target password-protected `.zip` file.
  - `wordlist` — Path to the password wordlist file.
- **Optional:**
  - `-o`, `--output` — Directory where extracted files will be saved (defaults to `extracted_text`).
  - `-h`, `--help` — Display the help message and exit.

### Example Output
```text
[*] Tested 100/1058 passwords...
[+] Password found: secret123
[+] Extracted contents to: /path/to/project/extracted_files
```

## Notes & Scope
- Intended strictly for authorized password recovery, educational exercises, and security auditing on archives you own or have explicit permission to test.
- Avoid committing large wordlists (such as `rockyou.txt`) or sensitive archives to the repository; use small synthetic test files in a `samples/` folder instead.