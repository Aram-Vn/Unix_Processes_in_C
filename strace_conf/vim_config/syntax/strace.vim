" strace colors matching the VS Code 'strace-log-syntax' setup
if exists('b:current_syntax') | finish | endif
syn case match
" Later rules win when two start at the same place
syn match straceOp /[|=*~]\|&&\|<<\|->\|=>\|&\ze\w\|\.\.\./
syn match straceNumber /\v[0-9A-Za-z_.]@1<!-?\d+(\.\d+)?>/
syn match straceHex /\<0x\x\+\>/
syn match straceConst /\v<[A-Z][A-Z0-9]*(_\w+)?>/
syn match straceSignal /\<SIG[A-Z0-9]\+\>/
syn match straceSignal /\v[\[ ]@1<=(HUP|INT|QUIT|ILL|TRAP|ABRT|BUS|FPE|KILL|USR1|SEGV|USR2|PIPE|ALRM|TERM|STKFLT|CHLD|CONT|STOP|TSTP|TTIN|TTOU|URG|XCPU|XFSZ|VTALRM|PROF|WINCH|IO|PWR|SYS|RTMIN|RTMAX|RT_\d+)[ \]]@=/
syn match straceField /\v<[a-z_]\w*\=@=|\&@1<=\w+|\(@1<=s\)@=/
syn match straceCall /\v<[a-z_]\w*\(@=/
syn match straceFd /\v%(\d|AT_FDCWD)@8<=\<%(unfinished|\.\.\.)@!%(-\>|[^<>]|\<[^<>]*\>)*\>/
syn region straceComment start=+/\*+ end=+\*/+ oneline contains=straceConst,straceSignal
syn match straceEscape /\\\%(x\x\x\|\o\{1,3}\|.\)/ contained
syn region straceString start=+"+ end=+"+ end=+$+ oneline contains=straceEscape
syn match straceWait /\v\<(unfinished|detached) \.\.\.\>/
syn match straceResumed /\v\<\.\.\. \w+ resumed\>/ contains=straceResumedCall
syn match straceResumedCall /\v(\.\.\. )@4<=\w+/ contained
" Return values
syn match straceNote /\v([) ]\= +(0x\x+|\d+) +)@40<=\((INJECTED|DELAYED)@![^()]*\)/
syn match straceWait /\v[) ]@1<=\= +\?( +ERESTART\w*)?/ contains=straceOp
syn match straceNote /\v(ERESTART\w* +)@30<=\([^)]*\)/
syn match straceError /\v[) ]@1<=\= +-1 +E[A-Z0-9]+( +\((INJECTED|DELAYED)@![^)]*\))?/ contains=straceEq
syn match straceEq /=/ contained
syn match straceInjected /\v\((INJECTED|DELAYED)[^)]*\)/
syn match straceDuration /\v\<\d+\.\d+\>$/
" Signals and exits
syn match straceSignal /--- \ze\%(SIG\|stopped\)\| ---$/
syn match straceSignal /stopped by SIG\w\+/
syn match straceError /\v\+\+\+ (killed by|exited with).*\+\+\+/
syn match straceNote /+++ exited with 0 +++/
syn match straceWait /+++ superseded by .*+++/
syn match straceNote /strace: .*$/
" Line prefixes
syn match straceIp /\v\[(\x{8,16}|\?{8,16})\] @=/
syn match straceTime /\v(^|^\s*|\] +|^\d+ +|^\d+\<[^>]*\> +)@40<=(\d\d:\d\d:\d\d(\.\d+)?|\d+\.\d+)\s@=/
syn match stracePid /\v^\d+(\<[^>]*\>)?\s+\S@=/
syn match stracePid /\v^\[pid +\d+[^\]]*\]/
" Stack traces (-k), hex dumps (-e read/write), summaries (-c)
syn match straceStack /^ > .*$/
syn match straceDump /\v^ \| \x{5,}  .*\|$/ contains=straceDumpOff,straceDumpAscii
syn match straceDumpOff /\v(^ \| )@3<=\x{5,}/ contained
syn match straceDumpAscii /\v%61c.*( \|$)@=/ contained
syn match straceSummary /\v^\s*([0-9.]+|[a-z]\w*)(\s+([0-9.]+|[a-z]\w*))+\s*$/ contains=straceSumNum,straceSumCall,straceSumErr
syn match straceSumNum /\v<[0-9.]+>/ contained
syn match straceSumCall /\v<[a-z]\w*>/ contained
syn match straceSumErr /\v(^\s*\d+\.\d+\s+\d+\.\d+\s+\d+\s+\d+\s+)@80<=\d+\s+[a-z]@=/ contained
syn match straceNote /\v^[- ]*-{6}[- ]*$/
syn match straceNote /\v^(.*<syscall>)@=(.*<(calls|errors|time|seconds|longest|shortest)>)@=[a-z%\/ -]+$/

function! s:Colors() abort
  hi straceCall     guifg=#FFD75F gui=bold cterm=bold ctermfg=221
  hi straceNumber   guifg=#E6E6E6 ctermfg=254
  hi straceHex      guifg=#8A8A8A ctermfg=245
  hi straceString   guifg=#CE9178 ctermfg=173
  hi straceEscape   guifg=#D7BA7D ctermfg=180
  hi straceFd       guifg=#5FAFAF gui=italic cterm=italic ctermfg=73
  hi straceConst    guifg=#4FC1FF ctermfg=75
  hi straceField    guifg=#9CDCFE ctermfg=117
  hi straceOp       guifg=#D4D4D4 ctermfg=188
  hi straceWait     guifg=#FF9E3B ctermfg=215
  hi straceSignal   guifg=#C586C0 ctermfg=175
  hi stracePid      guifg=#4EC9B0 gui=bold cterm=bold ctermfg=79
  hi straceComment  guifg=#6A9955 ctermfg=65
  hi straceTime     guifg=#7F8FBF ctermfg=103
  hi straceIp       guifg=#5F6F8F ctermfg=60
  hi straceDuration guifg=#A5D75F ctermfg=149
  hi straceStack    guifg=#A08060 gui=italic cterm=italic ctermfg=137
  hi straceError    guifg=#F44747 ctermfg=203
  hi straceInjected guifg=#FF5FD7 gui=bold,underline cterm=bold,underline ctermfg=206
  hi def link straceResumed straceWait
  hi def link straceResumedCall straceCall
  hi def link straceNote straceComment
  hi def link straceEq straceOp
  hi def link straceDump straceNumber
  hi def link straceDumpOff straceHex
  hi def link straceDumpAscii straceString
  hi def link straceSumNum straceNumber
  hi def link straceSumCall straceCall
  hi def link straceSumErr straceError
endfunction
call s:Colors()
augroup straceColors
  autocmd! ColorScheme * call s:Colors()
augroup END
let b:current_syntax = 'strace'
