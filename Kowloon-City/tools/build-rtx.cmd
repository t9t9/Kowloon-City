@echo off
setlocal
cd /d "%~dp0.."
python "..\Engine\Godot\install_rtao.py" "build\godot-49a825dc52c0f1892ff5ce5cdbbe7572c638d41a" || exit /b 1
set "PYTHONPATH=%CD%\..\Engine\Godot\.tools\scons"
set "VSCMD_SKIP_SENDTELEMETRY=1"
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cd build\godot-49a825dc52c0f1892ff5ce5cdbbe7572c638d41a
python -m SCons -j22 platform=windows arch=x86_64 target=template_release use_streamline=yes debug_symbols=no optimize=speed_trace lto=none d3d12=no vulkan=yes angle=no accesskit=no module_openxr_enabled=no module_webrtc_enabled=no module_websocket_enabled=no module_upnp_enabled=no module_enet_enabled=no module_multiplayer_enabled=no module_gltf_enabled=no module_fbx_enabled=no module_csg_enabled=no module_gridmap_enabled=no module_meshoptimizer_enabled=no module_mono_enabled=no module_theora_enabled=no module_lightmapper_rd_enabled=no module_mobile_vr_enabled=no module_basis_universal_enabled=no > ..\rtx-build.log 2>&1
exit /b %errorlevel%
