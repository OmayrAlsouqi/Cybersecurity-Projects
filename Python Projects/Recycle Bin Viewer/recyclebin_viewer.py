from pathlib import Path
import winreg


def get_sid_user(sid: str):
    # Resolve a Windows Security Identifier (SID) to a username via ProfileList.
    
    reg_path = rf"SOFTWARE\Microsoft\Windows NT\CurrentVersion\ProfileList\{sid}"
    
    try:
        with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, reg_path) as key:
            profile_path, _reg_type = winreg.QueryValueEx(key, "ProfileImagePath")
        return Path(profile_path).name or None
    except (OSError, KeyError):
        return None


def search_recycle_bins(recycle_root: Path = Path(r"C:\$Recycle.Bin")):
    # Enumerate SID folders in the Recycle Bin, map to users, and list entries.
    try:
        entries = sorted(recycle_root.iterdir(), key=lambda p: p.name.lower())
    except OSError as exc:
        raise SystemExit(f"Error accessing {recycle_root}: {exc}") from exc

    for entry in entries:
        if not entry.is_dir():
            continue

        user_name = get_sid_user(entry.name) or "Unknown User"
        print(f"Recycle Bin of User: {user_name} ({entry.name})")

        try:
            items = sorted(entry.iterdir(), key=lambda p: p.name.lower())
            for item in items:
                print(f"  - {item.name}")
        except PermissionError:
            print("  [!] Permission denied")
        except OSError as exc:
            print(f"  [!] Error reading directory: {exc}")

        print()


def main():
    search_recycle_bins()

if __name__ == "__main__":
    main()