@echo off
setlocal
cd /d "%~dp0"
set "ENGINE=%CD%\..\Engine\Godot"
set "GODOT=%ENGINE%\.tools\Godot_v4.8-stable_win64_console.exe"
if not exist Windows mkdir Windows
python "%ENGINE%\setup.py" || exit /b 1
call build-native.cmd || exit /b 1
if /i "%~1"=="rtx" (
    python tools\prepare-rtx.py || exit /b 1
    call tools\build-rtx.cmd || exit /b 1
)
"%GODOT%" --headless --path Godot --import || exit /b 1
"%GODOT%" --headless --path Godot --export-release "Windows Desktop" "%CD%\Windows\Kowloon-City.exe" || exit /b 1
if /i "%~1"=="rtx" (
    python tools\package.py || exit /b 1
) else (
    python tools\package.py --standard || exit /b 1
)
"%GODOT%" --headless --path Godot --script "%ENGINE%\notices.gd" -- "%CD%\Windows\THIRD_PARTY.txt" "%ENGINE%\.tools\godot-cpp-10.0.1-stable\LICENSE.md" || exit /b 1
copy /y Materials.txt Windows\Materials.txt >nul || exit /b 1
copy /y props.md Windows\props.md >nul || exit /b 1
copy /y Play.txt Windows\Play.txt >nul || exit /b 1
echo Kowloon City is ready in Windows.
exit /b 0
