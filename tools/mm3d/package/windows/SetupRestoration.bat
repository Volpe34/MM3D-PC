@echo off
rem Adds the game with Project Restoration (leoetlino's MM3D mod). Run Setup.bat first.
rem The original game stays: Play.bat starts it, PlayRestoration.bat starts this one.
cd /d "%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0setup\setup.ps1" -Restoration
echo.
pause
