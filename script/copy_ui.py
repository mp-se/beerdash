Import("env")
import shutil
from pathlib import Path

# Pre-build step: copy the gzipped UI assets from ui/dist to html/ so they are embedded in the firmware.
# If the UI has not been built, the assets already present in html/ are used.

project_root = Path(env.GetLaunchDir())
dist = project_root / "ui" / "dist" / "assets"
html = project_root / "html"

for src_name, dst_name in (("style.css.gz", "app.css.gz"), ("index.js.gz", "app.js.gz")):
    src = dist / src_name
    if src.exists():
        shutil.copy2(src, html / dst_name)
        print("Copied %s -> html/%s" % (src_name, dst_name))
    else:
        print("UI asset %s not found, using existing html/%s (run 'cd ui && npm run build')" % (src_name, dst_name))
