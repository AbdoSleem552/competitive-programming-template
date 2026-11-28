import os
import re

workspace = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tex_file = os.path.join(workspace, "latex", "template.tex")

with open(tex_file, "r", encoding="utf-8") as f:
    content = f.read()

# 1. Lowercase paths in template.tex
def repl(match):
    path = match.group(1)
    return r"\lstinputlisting{" + path.lower() + "}"

content = re.sub(r'\\lstinputlisting\{([^}]+)\}', repl, content)

with open(tex_file, "w", encoding="utf-8") as f:
    f.write(content)

# 2. Rename files to lowercase
for root, dirs, files in os.walk(workspace, topdown=False):
    if ".git" in root or ".temp_build" in root or "_minted" in root:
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
        if dir_name.startswith(".") or dir_name.startswith("_") or dir_name in ["latex", "pygments_styles", "themes", "assets", "cp_pygments_styles.egg-info"]:
            continue
        old_path = os.path.join(root, dir_name)
        new_path = os.path.join(root, dir_name.lower())
        if old_path != new_path:
            temp_path = old_path + "_tmp"
            os.rename(old_path, temp_path)
            os.rename(temp_path, new_path)

print("Renaming complete!")
