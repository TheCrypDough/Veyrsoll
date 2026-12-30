@echo off
setlocal
cd /d "%~dp0"
if exist "Saved\StagedBuilds\Windows\Veyrsoll.exe" (
    start "" "%~dp0Saved\StagedBuilds\Windows\Veyrsoll.exe" -windowed -ResX=1600 -ResY=900
    exit /b
)
for %%D in ("%UE_5_9_ROOT%" "%USERPROFILE%\Epic Games\UE_5.9" "%ProgramFiles%\Epic Games\UE_5.9") do (
    if exist "%%~D\Engine\Binaries\Win64\UnrealEditor.exe" (
        start "" "%%~D\Engine\Binaries\Win64\UnrealEditor.exe" "%~dp0Veyrsoll.uproject" -game -windowed -ResX=1600 -ResY=900 -NoSplash -NoP4 -NoLiveCoding -NoScreenMessages
        exit /b
    )
)
echo No staged build or Unreal Engine 5.9 installation found.
echo Build VeyrsollEditor and set UE_5_9_ROOT to the folder that contains Engine.
pause
exit /b 1
