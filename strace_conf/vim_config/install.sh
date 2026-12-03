#!/usr/bin/env bash
# Apply the strace colors to Vim on this machine (files go to ~/.vim, settings to ~/.vimrc).
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VIMDIR="$HOME/.vim"; VIMRC="$HOME/.vimrc"
command -v vim >/dev/null || { echo "error: vim not found" >&2; exit 1; }
vim --version | grep -q '+syntax' || { echo "error: this vim has no +syntax (try: sudo apt install vim)" >&2; exit 1; }

mkdir -p "$VIMDIR/syntax" "$VIMDIR/ftdetect"
for f in syntax/strace.vim ftdetect/strace.vim; do
  if [ -f "$VIMDIR/$f" ] && ! cmp -s "$HERE/$f" "$VIMDIR/$f"; then
    cp "$VIMDIR/$f" "$VIMDIR/$f.bak-$(date +%Y%m%d-%H%M%S)"; echo "backup: $VIMDIR/$f.bak-*"
  fi
  cp "$HERE/$f" "$VIMDIR/$f"; echo "installed: $VIMDIR/$f"
done

if [ -f "$VIMRC" ] && grep -q '>>> strace_conf >>>' "$VIMRC"; then
  # replace the existing block with the current one
  tmp="$(mktemp)"
  awk -v blk="$HERE/vimrc" '
    /^" >>> strace_conf >>>/ { while ((getline l < blk) > 0) print l; skip=1; next }
    /^" <<< strace_conf <<</ { skip=0; next }
    !skip' "$VIMRC" > "$tmp"
  cat "$tmp" > "$VIMRC"; rm -f "$tmp"; echo "updated block in: $VIMRC"
else
  [ -s "$VIMRC" ] && printf '\n' >> "$VIMRC"
  cat "$HERE/vimrc" >> "$VIMRC"; echo "added block to: $VIMRC"
fi

if vim -u "$VIMRC" -Nes -c 'edit '"$HERE"'/../example.strace' -c 'if &ft !=# "strace" | cquit | endif' -c 'qa!' </dev/null; then
  echo "check: example.strace opens with filetype=strace"
else
  echo "warning: filetype was not detected as strace" >&2; exit 1
fi
echo "Done. Try: vim $(cd "$HERE/.." && pwd)/example.strace"
