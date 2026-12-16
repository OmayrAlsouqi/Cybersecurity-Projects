# Recycle Bin Viewer
A lightweight Windows forensics CLI utility that enumerates user SID folders in `C:\$Recycle.Bin`, maps each SID to its corresponding username via the Windows Registry (`ProfileList`), and lists the contents of each Recycle Bin.

## Features
- Enumerates SID directories under `C:\$Recycle.Bin` using `pathlib`
- Resolves Windows Security Identifiers (SIDs) to usernames via `winreg` (`HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\ProfileList`)
- Handles unreadable/restricted directories and missing registry keys
- Uses the Python standard library only (no third-party dependencies required)

## Prerequisites
- **Windows** operating system (requires `winreg` and `C:\$Recycle.Bin`)
- **Python 3**
- **Administrator privileges** (recommended/required to view Recycle Bins belonging to other user accounts)

## Setup
No external packages are required. Ensure Python 3 is installed on Windows, then run the script from your project directory:

```bash
python --version
```

## Usage
This script runs directly with no required command-line arguments.

```bash
python recyclebin_viewer.py
```

### Example Output
```text
Recycle Bin of User: Alice (S-1-5-21-1234567890-123456789-1234567890-1001)
  - $I1AB2C3.txt
  - $R1AB2C3.txt
  - desktop.ini

Recycle Bin of User: Unknown User (S-1-5-18)
  [!] Permission denied
```

## Notes & Scope
- Intended strictly for authorized digital forensics, incident response, educational exercises, and auditing Windows systems you own or have explicit permission to inspect.
- Viewing files inside other users' Recycle Bins without elevated privileges will typically result in `Permission denied`.