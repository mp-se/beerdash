import subprocess

# Falls back to "dev" when the project is not a git repository (or git is missing)
try:
    revision = (
        subprocess.check_output(["git", "rev-parse", "HEAD"], stderr=subprocess.DEVNULL)
        .strip()
        .decode("utf-8")
    )
    revision = ".." + revision[-6:]
except Exception:
    revision = "dev"

print("-D CFG_GITREV='\"%s\"'" % revision)
