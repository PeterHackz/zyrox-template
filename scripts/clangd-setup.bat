@ECHO OFF

set CurrDirName=%cd%

(
    echo CompileFlags:
    echo   Add:
    echo     - -I/lib/llvm-18/include/
    echo     - -I%CurrDirName%\include
    echo     - -xc
    echo     - -std=c11
) > .clangd