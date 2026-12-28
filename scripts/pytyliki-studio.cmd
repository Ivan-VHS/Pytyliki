@echo off
setlocal
set "PYTYLIKI_CLI=%~dp0pytyliki-workbench-cli.exe"
set "PYTYLIKI_DESKTOP=%~dp0..\share\pytyliki\desktop\pytyliki_desktop.py"

if not exist "%PYTYLIKI_DESKTOP%" (
    echo Pytyliki Studio is not installed completely: "%PYTYLIKI_DESKTOP%" is missing. 1>&2
    exit /b 1
)

python "%PYTYLIKI_DESKTOP%" %*
exit /b %ERRORLEVEL%
