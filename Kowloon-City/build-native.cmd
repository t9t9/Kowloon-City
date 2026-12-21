@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
if not exist Godot\bin mkdir Godot\bin
set "VSCMD_SKIP_SENDTELEMETRY=1"
if not defined VCToolsInstallDir call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
rustc --edition=2021 --test ..\Engine\Physics\foot_motion.rs -o build\walk_tests.exe || exit /b 1
build\walk_tests.exe || exit /b 1
rustc --edition=2021 --crate-type staticlib --crate-name foot -C opt-level=3 -C panic=abort ..\Engine\Physics\foot_motion.rs -o build\foot.lib || exit /b 1
set "PYTHONPATH=%CD%\..\Engine\Godot\.tools\scons"
python -m SCons -j8 platform=windows arch=x86_64 target=template_release "build_profile=%CD%\..\Engine\Godot\profile.json" || exit /b 1
