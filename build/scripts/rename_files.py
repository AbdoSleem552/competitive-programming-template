import os
import re

workspace = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
catalog_file = os.path.join(workspace, "latex", "catalog.yaml")

with open(catalog_file, "r", encoding="utf-8") as f:
    content = f.read()

# 1. Lowercase .cpp paths in latex/catalog.yaml
content = re.sub(
    r'^(\s*(?:file:\s*|-\s*file:\s*))(.+\.cpp)$',
    lambda m: m.group(1) + m.group(2).lower(),
    content,
    flags=re.MULTILINE,
)

with open(catalog_file, "w", encoding="utf-8") as f:
    f.write(content)

# 2. Rename files and topic directories to lowercase
for root, dirs, files in os.walk(workspace, topdown=False):
    if ".git" in root or ".temp_build" in root or "_minted" in root or os.sep + "latex" in root:
        continue

    for file in files:
        if file.endswith(".cpp"):
            old_path = os.path.join(root, file)
            new_path = os.path.join(root, file.lower())
            if old_path != new_path:
                temp_path = old_path + ".tmp"
                os.rename(old_path, temp_path)
                os.rename(temp_path, new_path)

    for dir_name in dirs:
        if dir_name.startswith(".") or dir_name.startswith("_") or dir_name in ["latex", "dist", "cp_pygments_styles.egg-info"]:
            continue
        old_path = os.path.join(root, dir_name)
        new_path = os.path.join(root, dir_name.lower())
        if old_path != new_path:
            temp_path = old_path + "_tmp"
            os.rename(old_path, temp_path)
            os.rename(temp_path, new_path)

print("Renaming complete!")
