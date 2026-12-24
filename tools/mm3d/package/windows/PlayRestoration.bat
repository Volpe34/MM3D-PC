@echo off
rem Majora's Mask 3D with Project Restoration (SetupRestoration.bat prepares it).
rem Its saves are in data\savedata_restoration, apart from the original game's.
setlocal
set MM3D_VARIANT=Restoration
call "%~dp0Play.bat" %*
