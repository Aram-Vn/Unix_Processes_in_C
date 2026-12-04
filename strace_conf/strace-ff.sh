#!/usr/bin/env bash
# Trace a program with one file per process, named after the program each process ran.
#
#   strace-ff.sh ./a.out [args...]
#   strace-ff.sh -yy -e trace=pipe2,dup2,close,execve,wait4 -- ./a.out [args...]
#
# Creates trace.<PID>.<program>.strace files in the current directory and prints a process tree.
# Old trace.*.strace files from a previous run are deleted first.
# Set PREFIX=name to use name.<PID>.<program>.strace instead.
set -euo pipefail

if [ $# -eq 0 ]; then
  sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'
  exit 1
fi

opts=()
if printf '%s\n' "$@" | grep -qx -- '--'; then
  while [ "$1" != "--" ]; do opts+=("$1"); shift; done
  shift
fi

prefix="${PREFIX:-trace}"
command -v strace >/dev/null || { echo "error: strace not found" >&2; exit 1; }
rm -f -- "$prefix".*.strace

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

# Ctrl+C stops the traced program; this script keeps running to save the files.
# (A trap with a command, unlike an ignored signal, is not inherited by strace or the program.)
trap 'echo " (interrupted, saving traces)" >&2' INT
rc=0
strace -ff -o "$tmp/t" "${opts[@]}" -- "$@" || rc=$?
trap - INT

python3 -I - "$tmp" "$prefix" <<'PY'
import os, re, sys

tmp, prefix = sys.argv[1:]
procs = {}
for f in os.listdir(tmp):
    pid = int(f.split(".")[-1])
    text = open(os.path.join(tmp, f), errors="replace").read()
    execs = re.findall(r'^execve\("([^"]*)".*\) = 0', text, re.M)
    children = [int(c) for c in re.findall(r'^(?:clone3?|v?fork)\(.*\) = (\d+)', text, re.M)]
    end = re.findall(r'^\+\+\+ (.*) \+\+\+$', text, re.M)
    procs[pid] = dict(text=text, prog=os.path.basename(execs[-1]) if execs else None,
                      children=children, end=end[-1] if end else "still running?")

parent = {c: p for p, info in procs.items() for c in info["children"]}

def name(pid):
    info = procs[pid]
    if info["prog"]:
        return info["prog"]
    p = parent.get(pid)
    return (name(p) + "-child") if p in procs else "unknown"

def safe(s):
    return re.sub(r'[^A-Za-z0-9._-]', '_', s)

for pid, info in procs.items():
    info["file"] = f"{prefix}.{pid}.{safe(name(pid))}.strace"
    with open(info["file"], "w") as out:
        out.write(info["text"])

def show(pid, depth):
    info = procs[pid]
    print(f"{'    ' * depth}{pid}  {name(pid):<16} {info['end']:<24} {info['file']}")
    for c in sorted(info["children"]):
        if c in procs:
            show(c, depth + 1)

print("\nPID    program          how it ended             file")
for root in sorted(p for p in procs if p not in parent):
    show(root, 0)
PY
exit "$rc"
