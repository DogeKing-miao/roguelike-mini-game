@echo off
setlocal
set "ROOT=%~dp0"
set "EXE=%ROOT%x64\Release\game.exe"

if not exist "%EXE%" (
    call "%ROOT%build.bat"
    if errorlevel 1 exit /b 1
)

pushd "%ROOT%"
"x64\Release\game.exe"
set "CODE=%ERRORLEVEL%"
popd
exit /b %CODE%
