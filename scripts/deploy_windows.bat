@echo off
REM Enterprise Deployment Script for Windows
REM Packages application with Qt6 runtime dependencies

echo ========================================
echo Storage I/O Scheduler - Windows Deployment
echo ========================================
echo.

REM Check if Qt6 is available
where windeployqt >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: windeployqt not found. Qt6 bin directory must be in PATH.
    echo Add Qt6 bin to PATH: C:\Qt\6.x.x\mingw_64\bin
    exit /b 1
)

REM Check if build exists
if not exist build\gui\storage-scheduler-gui.exe (
    echo ERROR: GUI executable not found. Run cmake build first.
    exit /b 1
)

REM Create deployment directory
set DEPLOY_DIR=deploy\windows
if exist %DEPLOY_DIR% rmdir /s /q %DEPLOY_DIR%
mkdir %DEPLOY_DIR%

echo.
echo [1/5] Copying executables...
copy build\cli\storage-scheduler.exe %DEPLOY_DIR%\
copy build\gui\storage-scheduler-gui.exe %DEPLOY_DIR%\

echo [2/5] Deploying Qt6 dependencies...
windeployqt %DEPLOY_DIR%\storage-scheduler-gui.exe --release --no-translations

echo [3/5] Copying documentation...
mkdir %DEPLOY_DIR%\docs
copy README.md %DEPLOY_DIR%\
copy LICENSE %DEPLOY_DIR%\
copy docs\*.md %DEPLOY_DIR%\docs\

echo [4/5] Creating shortcuts...
echo [InternetShortcut] > %DEPLOY_DIR%\Documentation.url
echo URL=file:///%CD%\%DEPLOY_DIR%\README.md >> %DEPLOY_DIR%\Documentation.url

echo [5/5] Creating installer metadata...
(
echo Product: Storage I/O Scheduler
echo Version: 1.0.0
echo Architecture: x64
echo Build Date: %DATE%
echo.
echo Contents:
echo - storage-scheduler.exe ^(CLI^)
echo - storage-scheduler-gui.exe ^(GUI^)
echo - Qt6 runtime libraries
echo - Documentation
) > %DEPLOY_DIR%\VERSION.txt

echo.
echo ========================================
echo Deployment Complete!
echo ========================================
echo.
echo Package location: %DEPLOY_DIR%
echo.
echo Contents:
dir /B %DEPLOY_DIR%
echo.
echo To create installer:
echo   1. Install Inno Setup: https://jrsoftware.org/isinfo.php
echo   2. Run: iscc scripts\installer.iss
echo.
echo To create ZIP:
echo   powershell Compress-Archive -Path %DEPLOY_DIR% -DestinationPath storage-scheduler-windows-x64.zip
echo.

pause
