autocmd BufNewFile,BufRead *.strace setlocal filetype=strace
autocmd BufRead *.log if getline(1) =~# '\v^(\[pid +\d+\] |\d+ +)?([0-9:.]+ +)?execve\("' | setlocal filetype=strace | endif
