@echo off
REM Script de build pour Windows

echo =======================================
echo Simbase Activator - Build Script (Windows)
echo =======================================

REM Vérifier si CMake est installé
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo [ERREUR] CMake n'est pas installe. Telechargez-le depuis https://cmake.org/download/
    exit /b 1
)

REM Créer le dossier build
echo [INFO] Creation du dossier build...
if not exist build mkdir build
cd build

REM Configurer avec CMake
echo [INFO] Configuration CMake...
cmake .. -G "Visual Studio 17 2022" -A x64

REM Compiler
echo [INFO] Compilation...
cmake --build . --config Release

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [SUCCES] Build reussi!
    echo [INFO] Executable: .\build\Release\simbase_activator.exe
    echo.
    echo Pour lancer l'application:
    echo   .\build\Release\simbase_activator.exe
) else (
    echo [ERREUR] Erreur de compilation
    exit /b 1
)

cd ..
