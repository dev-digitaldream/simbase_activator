@echo off
REM Script pour creer une application portable Windows

echo ========================================
echo Creation d'une App Portable Windows
echo ========================================
echo.

REM Verifier que le build existe
if not exist "build\Release\simbase_activator.exe" (
    echo [ERREUR] build\Release\simbase_activator.exe n'existe pas
    echo Compilez d'abord avec build.bat
    exit /b 1
)

set APP_NAME=SimbaseActivator
set VERSION=2.0.0
set PORTABLE_DIR=SimbaseActivator-Portable

echo [INFO] Creation du dossier portable...
if exist "%PORTABLE_DIR%" rmdir /s /q "%PORTABLE_DIR%"
mkdir "%PORTABLE_DIR%"

echo [INFO] Copie de l'executable...
copy "build\Release\simbase_activator.exe" "%PORTABLE_DIR%\SimbaseActivator.exe"

echo [INFO] Creation d'un README...
(
echo Simbase Activator - Application Portable
echo =========================================
echo.
echo Version: %VERSION%
echo.
echo UTILISATION:
echo ------------
echo Double-cliquez sur SimbaseActivator.exe pour lancer l'application.
echo.
echo CONFIGURATION:
echo --------------
echo 1. Entrez votre cle API Simbase
echo 2. Selectionnez votre fichier CSV
echo 3. Cliquez sur "Traiter les SIM"
echo.
echo FORMAT CSV:
echo -----------
echo Le fichier CSV doit contenir les colonnes:
echo - iccid
echo - device_name
echo.
echo Exemple:
echo iccid,device_name
echo 8944538532071068732,Capteur A1
echo 8944538532071042174,Dispositif B2
echo.
echo SUPPORT:
echo --------
echo Documentation API: https://developer.simbase.com
echo Contact: support@simbase.io
echo.
echo Copyright ^(c^) 2024 Mohammed. Tous droits reserves.
) > "%PORTABLE_DIR%\README.txt"

echo [INFO] Copie du fichier CSV d'exemple...
if exist "example.csv" (
    copy "example.csv" "%PORTABLE_DIR%\example.csv"
)

echo.
echo [SUCCES] Application portable creee avec succes!
echo.
echo [INFO] Emplacement: .\%PORTABLE_DIR%\
echo [INFO] Taille executable:
dir "%PORTABLE_DIR%\SimbaseActivator.exe" | find ".exe"
echo.
echo [INFO] Pour distribuer:
echo    1. Compresser le dossier %PORTABLE_DIR% en ZIP
echo    2. Partager le fichier ZIP
echo.
echo [INFO] Pour lancer maintenant:
echo    %PORTABLE_DIR%\SimbaseActivator.exe
echo.

REM Proposer de creer un ZIP
echo Voulez-vous creer un fichier ZIP maintenant? (O/N)
set /p CREATE_ZIP=
if /i "%CREATE_ZIP%"=="O" (
    echo [INFO] Creation du ZIP...
    powershell Compress-Archive -Path "%PORTABLE_DIR%" -DestinationPath "SimbaseActivator-v%VERSION%-Windows.zip" -Force
    if exist "SimbaseActivator-v%VERSION%-Windows.zip" (
        echo [SUCCES] ZIP cree: SimbaseActivator-v%VERSION%-Windows.zip
        dir "SimbaseActivator-v%VERSION%-Windows.zip" | find ".zip"
    )
)

echo.
echo Termine!
pause
