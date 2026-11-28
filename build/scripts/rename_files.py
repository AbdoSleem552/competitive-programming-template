"""Normalize content/ topic folders, .cpp filenames, and build/catalog.yaml paths to lowercase."""

import os
import re
from pathlib import Path


workspace = Path(__file__).resolve().parents[2]
content_dir = workspace / "content"
catalog_file = workspace / "build" / "catalog.yaml"

text = catalog_file.read_text(encoding="utf-8")
text = re.sub(
    r"^(\s*(?:-\s*)?file:\s*)(.+\.cpp)$",
    lambda m: m.group(1) + m.group(2).lower(),
    text,
    flags=re.MULTILINE,
)
catalog_file.write_text(text, encoding="utf-8")

for root, dirs, files in os.walk(content_dir, topdown=False):
    root_path = Path(root)
    if root_path.name == "descriptions":
        continue

    for file in files:
        if file.endswith(".cpp"):
            old_path = root_path / file
            new_path = root_path / file.lower()
            if old_path != new_path:
                temp_path = root_path / (file + ".tmp")
                old_path.rename(temp_path)
                temp_path.rename(new_path)

    for dir_name in dirs:
        if dir_name.startswith(".") or dir_name == "descriptions":
            continue
        old_path = root_path / dir_name
        new_path = root_path / dir_name.lower()
        if old_path != new_path:
            temp_path = root_path / (dir_name + "_tmp")
            old_path.rename(temp_path)
            temp_path.rename(new_path)

print("Renaming complete!")
