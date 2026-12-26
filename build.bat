@echo off
setlocal
set "ROOT=%~dp0"
set "CONFIG=%~1"
if not defined CONFIG set "CONFIG=Release"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "MSBUILD="

if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
)

if not defined MSBUILD (
    where msbuild >nul 2>&1
    if errorlevel 1 (
        echo [ERROR] MSBuild not found. Install Visual Studio with C++ tools.
        exit /b 1
    )
    set "MSBUILD=msbuild"
)

"%MSBUILD%" "%ROOT%game.slnx" /p:Configuration=%CONFIG% /p:Platform=x64 /m /nologo /v:minimal
exit /b %ERRORLEVEL%
