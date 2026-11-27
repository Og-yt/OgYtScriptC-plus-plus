@echo off
setlocal

for %%F in (*.go) do (
    echo Building %%~nF.dll
    go build -buildmode=c-shared -o "%%~nF.dll" "%%F"

    if errorlevel 1 (
        echo FAILED: %%F
    )
)

endlocal
pause