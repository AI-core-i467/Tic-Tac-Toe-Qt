
@echo off
setlocal
title XO Game Launcher
color 0B

echo ==========================================
echo          TIC TAC TOE - XO
echo       Build and Launch Utility
echo ==========================================
echo.

set "PROJECT_DIR=%~dp0"
set "BUILD_DIR=%PROJECT_DIR%build"

echo Project directory:
echo %PROJECT_DIR%
echo.

echo [1/5] CMake detection

where cmake.exe >nul 2>nul
if not errorlevel 1 (
    for /f "delims=" %%I in ('where cmake.exe') do (
        set "CMAKE_EXE=%%I"
        goto CMAKE_FOUND
    )
)

set /p "CMAKE_EXE=Enter full path to cmake.exe: "

:CMAKE_FOUND
if not exist "%CMAKE_EXE%" (
    echo ERROR: CMake executable not found.
    goto ERROR
)

echo.
echo [2/5] Qt detection
set /p "QT_ROOT=Enter Qt MinGW installation folder: "

if not exist "%QT_ROOT%\bin\Qt6Core.dll" (
    echo ERROR: Qt installation path is invalid.
    goto ERROR
)

echo.
echo [3/5] MinGW detection
set /p "MINGW_BIN=Enter MinGW bin folder: "

if not exist "%MINGW_BIN%\g++.exe" (
    echo ERROR: g++.exe not found.
    goto ERROR
)

if not exist "%MINGW_BIN%\mingw32-make.exe" (
    echo ERROR: mingw32-make.exe not found.
    goto ERROR
)

set "MAKE_EXE=%MINGW_BIN%\mingw32-make.exe"
set "GXX_EXE=%MINGW_BIN%\g++.exe"

if not exist "%PROJECT_DIR%CMakeLists.txt" (
    echo ERROR: CMakeLists.txt was not found in project folder.
    goto ERROR
)

echo.
echo [4/5] Configuring project

pushd "%PROJECT_DIR%" || goto ERROR

"%CMAKE_EXE%" -S "." -B "build" -G "MinGW Makefiles" ^
 "-DCMAKE_PREFIX_PATH=%QT_ROOT%" ^
 "-DCMAKE_MAKE_PROGRAM=%MAKE_EXE%" ^
 "-DCMAKE_CXX_COMPILER=%GXX_EXE%"

if errorlevel 1 (
    popd
    echo ERROR: CMake configuration failed.
    goto ERROR
)

echo.
echo Building project...

"%CMAKE_EXE%" --build "build"

if errorlevel 1 (
    popd
    echo ERROR: Build failed.
    goto ERROR
)

popd

echo.
echo [5/5] Launching game

set "PATH=%QT_ROOT%\bin;%MINGW_BIN%;%PATH%"

if not exist "%BUILD_DIR%\XO_GUI.exe" (
    echo ERROR: XO_GUI.exe was not found.
    goto ERROR
)

start "" "%BUILD_DIR%\XO_GUI.exe"

echo.
echo Game launched successfully!
goto END

:ERROR
echo.
echo ==========================================
echo An error occurred.
echo Check the paths and project configuration.
echo ==========================================
pause
exit /b 1

:END
endlocal
exit /b 0
