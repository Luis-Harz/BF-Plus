if exists("b:current_syntax")
    finish
endif

syntax match bfError "\d\+"
syntax match bfUnmatchedBracket "[\]}:]"
syntax match bfArithmeticOperator "[+-]" nextgroup=bfArithmeticAmount
syntax match bfArithmeticAmount   "\d\{4}\d\@!" contained
syntax match bfSetOperator "=" nextgroup=bfSetAmount
syntax match bfSetAmount   "\d\{4}\d\@!" contained
syntax match bfPointer       "[<>]" nextgroup=bfPointerAmount
syntax match bfPointerAmount "\d\{4}\d\@!" contained
syntax match bfRandomError    "?\(\d\{4}\d\@!\)\@!"
syntax match bfRandomOperator "?\(\d\{4}\d\@!\)\@=" nextgroup=bfRandomAmount
syntax match bfRandomAmount   "\d\{4}" contained
syntax match bfIO "[.,]"
syntax match bfIfCompare         "\d\{4}" contained
syntax match bfIfCompareRangeErr "\([1-9]\d\{3}\|025[6-9]\|02[6-9]\d\|0[3-9]\d\{2}\)" contained

syntax cluster bfAllCommands contains=bfError,bfArithmeticOperator,bfSetOperator,bfPointer,bfRandomError,bfRandomOperator,bfIO,bfLoopRegion,bfIfRegion,bfIfErrorRegion

syntax region bfLoopRegion
    \ matchgroup=bfLoopDelimiter
    \ start="\["
    \ end="\]"
    \ contains=@bfAllCommands

syntax region bfIfErrorRegion
    \ matchgroup=bfIfError
    \ start="{\(\d\{4}\d\@!\)\@!"
    \ end="}"
    \ contains=@bfAllCommands

syntax region bfIfRegion
    \ matchgroup=bfIfError
    \ start="{\(\d\{4}\d\@!\)\@="
    \ end="}"
    \ contains=@bfAllCommands,bfIfCompare,bfIfCompareRangeErr,bfIfElseRegion

syntax region bfIfElseRegion
    \ matchgroup=bfIfSeparator
    \ start=":"
    \ end="}"me=s-1
    \ contained
    \ contains=@bfAllCommands

syntax match bfIfDelimiter "{\(\d\{4}\d\@!\)\@=\([^{}]\|{[^{}]*}\)*:"

function! s:ApplyBFPlusColors()
    highlight bfArithmeticOperator guifg=#ffcc66 ctermfg=221 gui=bold cterm=bold
    highlight bfArithmeticAmount   guifg=#a6e3a1 ctermfg=114
    highlight bfSetOperator        guifg=#fab387 ctermfg=215 gui=bold cterm=bold
    highlight bfSetAmount          guifg=#a6e3a1 ctermfg=114
    highlight bfPointer            guifg=#89dceb ctermfg=117 gui=bold cterm=bold
    highlight bfPointerAmount      guifg=#94e2d5 ctermfg=116
    highlight bfRandomOperator     guifg=#eba0ac ctermfg=217 gui=bold cterm=bold
    highlight bfRandomAmount       guifg=#f2cdcd ctermfg=224
    highlight bfIO                 guifg=#f5c2e7 ctermfg=218 gui=bold cterm=bold
    highlight bfLoopDelimiter      guifg=#f9e2af ctermfg=223 gui=bold cterm=bold
    highlight bfIfDelimiter        guifg=#cba6f7 ctermfg=183 gui=bold cterm=bold
    highlight bfIfSeparator        guifg=#f38ba8 ctermfg=210 gui=bold cterm=bold
    highlight bfIfCompare          guifg=#b4befe ctermfg=147 gui=bold cterm=bold
    highlight bfError              guifg=#11111b guibg=#f38ba8 ctermfg=233 ctermbg=210 gui=bold cterm=bold
    highlight link bfUnmatchedBracket    bfError
    highlight link bfRandomError         bfError
    highlight link bfIfError             bfError
    highlight link bfIfCompareRangeErr   bfError
endfunction

call s:ApplyBFPlusColors()

augroup BFPlusColors
    autocmd!
    autocmd ColorScheme * call s:ApplyBFPlusColors()
augroup END

let b:current_syntax = "bfplus"
