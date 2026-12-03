#!/usr/bin/env bash
# Apply the strace setup to VS Code on this machine.
#   ./install.sh                 extension + colors + Ctrl+Alt+S shortcut (all projects)
#   ./install.sh /path/to/proj   also copy tasks/launch into proj/.vscode and treat proj's *.log as strace
# Overrides: VSCODE_USER_DIR (default ~/.config/Code/User), VSCODE_EXTENSIONS_DIR
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
USER_DIR="${VSCODE_USER_DIR:-$HOME/.config/Code/User}"
PROJECT="${1:-}"
CODE_ARGS=()
[ -n "${VSCODE_EXTENSIONS_DIR:-}" ] && CODE_ARGS+=(--extensions-dir "$VSCODE_EXTENSIONS_DIR")
for cmd in code python3; do command -v "$cmd" >/dev/null || { echo "error: '$cmd' not found" >&2; exit 1; }; done
[ -z "$PROJECT" ] || [ -d "$PROJECT" ] || { echo "error: '$PROJECT' is not a directory" >&2; exit 1; }

echo "1/3 Installing the strace syntax extension"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
python3 -I - "$HERE/extension" "$TMP/strace-log-syntax.vsix" <<'PY'
import json, os, sys, zipfile
src, out = sys.argv[1:]
pkg = json.load(open(os.path.join(src, "package.json")))
manifest = f'''<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011">
<Metadata><Identity Language="en-US" Id="{pkg["name"]}" Version="{pkg["version"]}" Publisher="{pkg["publisher"]}"/><DisplayName>{pkg["displayName"]}</DisplayName><Description>{pkg["description"]}</Description></Metadata>
<Installation><InstallationTarget Id="Microsoft.VisualStudio.Code"/></Installation><Dependencies/>
<Assets><Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true"/></Assets>
</PackageManifest>'''
types = '<?xml version="1.0" encoding="utf-8"?><Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension=".json" ContentType="application/json"/><Default Extension=".vsixmanifest" ContentType="text/xml"/></Types>'
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
    z.writestr("[Content_Types].xml", types)
    z.writestr("extension.vsixmanifest", manifest)
    for root, _, files in os.walk(src):
        for f in files:
            full = os.path.join(root, f)
            z.write(full, "extension/" + os.path.relpath(full, src))
PY
code "${CODE_ARGS[@]}" --install-extension "$TMP/strace-log-syntax.vsix" --force 2>&1 | grep -v DeprecationWarning | grep -v trace-deprecation

echo "2/3 Merging colors and shortcut into $USER_DIR"
mkdir -p "$USER_DIR"
python3 -I - "$HERE" "$USER_DIR" "$PROJECT" <<'PY'
import json, os, shutil, sys, time
here, user_dir, project = sys.argv[1:]
stamp = time.strftime("%Y%m%d-%H%M%S")

def load(path, empty):
    if not os.path.exists(path) or not open(path).read().strip():
        return empty
    try:
        return json.load(open(path))
    except json.JSONDecodeError:
        sys.exit(f"error: {path} has comments or trailing commas, so it can't be merged safely.\n"
                 f"       Copy the entries from {here}/settings.json or keybindings.json by hand.")

def save(path, data):
    if os.path.exists(path):
        shutil.copy2(path, f"{path}.bak-{stamp}")
        print(f"   backup: {path}.bak-{stamp}")
    with open(path, "w") as f:
        f.write(json.dumps(data, indent=2, ensure_ascii=False) + "\n")
    print(f"   updated: {path}")

def merge(dst, src):
    for k, v in src.items():
        if k == "editor.tokenColorCustomizations":
            cur = dst.setdefault(k, {})
            rules = [r for r in cur.get("textMateRules", []) if not str(r.get("scope", "")).startswith("source.strace")]
            cur["textMateRules"] = rules + v["textMateRules"]
        elif isinstance(v, dict) and isinstance(dst.get(k), dict):
            merge(dst[k], v)
        else:
            dst[k] = v

ours = json.load(open(os.path.join(here, "settings.json")))
path = os.path.join(user_dir, "settings.json")
settings = load(path, {}); merge(settings, ours); save(path, settings)

path = os.path.join(user_dir, "keybindings.json")
keys = load(path, [])
for kb in json.load(open(os.path.join(here, "keybindings.json"))):
    keys = [k for k in keys if not (k.get("key") == kb["key"] and k.get("command") == kb["command"])] + [kb]
save(path, keys)

if project:
    vs = os.path.join(project, ".vscode"); os.makedirs(vs, exist_ok=True)
    print(f"3/3 Setting up project {project}")
    for name in ("tasks.json", "launch.json"):
        dst = os.path.join(vs, name)
        if os.path.exists(dst):
            print(f"   skipped: {dst} already exists")
        else:
            shutil.copy2(os.path.join(here, name), dst); print(f"   created: {dst}")
    path = os.path.join(vs, "settings.json")
    s = load(path, {}); s.setdefault("files.associations", {})["*.log"] = "strace"; save(path, s)
else:
    print("3/3 No project given: skipped tasks/launch (run: ./install.sh /path/to/project)")
PY
echo "Done. In VS Code run: Developer: Reload Window"
