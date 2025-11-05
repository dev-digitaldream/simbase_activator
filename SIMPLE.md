# 🎯 Guide Ultra-Simplifié

**Pour les débutants qui veulent juste utiliser l'application.**

---

## 🍎 Sur Mac

### Étape 1 : Ouvrir le Terminal
- Appuyez sur `Cmd + Espace`
- Tapez "Terminal"
- Appuyez sur Entrée

### Étape 2 : Copier-coller ces 3 lignes
```bash
git clone https://github.com/dev-digitaldream/simbase_activator.git
cd simbase_activator
./build.sh
```

### Étape 3 : Lancer l'application
```bash
./build/simbase_activator
```

**C'est tout !** L'application s'ouvre.

---

## 🪟 Sur Windows

### Étape 1 : Ouvrir PowerShell
- Appuyez sur `Win + X`
- Cliquez sur "Windows PowerShell"

### Étape 2 : Installer les prérequis (une seule fois)

**A) Installer Git**
- Aller sur https://git-scm.com/download/win
- Télécharger et installer
- Redémarrer PowerShell

**B) Installer CMake**
- Aller sur https://cmake.org/download/
- Télécharger "Windows x64 Installer"
- Installer et cocher "Add CMake to PATH"

**C) Installer Visual Studio 2022**
- Aller sur https://visualstudio.microsoft.com/downloads/
- Télécharger "Community 2022" (gratuit)
- Lors de l'installation, cocher "Desktop development with C++"

**D) Installer les bibliothèques**
```powershell
cd C:\
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install fltk:x64-windows curl:x64-windows
```

### Étape 3 : Compiler l'application
```powershell
cd $HOME\Documents
git clone https://github.com/dev-digitaldream/simbase_activator.git
cd simbase_activator
.\build.bat
```

### Étape 4 : Lancer l'application
```powershell
.\build\Release\simbase_activator.exe
```

**C'est tout !** L'application s'ouvre.

---

## 📱 Utiliser l'application

### 1. Entrer votre clé API Simbase
Dans le premier champ, tapez votre clé API (commence par `sk_live_...`).

### 2. Choisir votre fichier CSV
- Cliquez sur "Choisir un fichier..."
- Sélectionnez votre fichier CSV

**Format du CSV** :
```csv
iccid,device_name
8944538532071068732,Capteur A1
8944538532071042174,Dispositif B2
```

### 3. Prévisualiser (optionnel)
Cliquez sur "Prévisualiser" pour voir vos données.

### 4. Tester en simulation
- Laissez cochée la case "Mode simulation"
- Cliquez sur "Traiter les SIM"
- Vérifiez les résultats dans le journal

### 5. Traiter pour de vrai
- Décochez "Mode simulation"
- Cliquez sur "Traiter les SIM"
- Attendez que le traitement se termine

### 6. Exporter les résultats
Cliquez sur "Exporter résultats" pour sauvegarder un CSV avec les résultats.

---

## 🎁 Créer une app à partager

### Sur Mac
```bash
# Après avoir compilé
./create-standalone.sh

# Choisir option 1 (Exécutable simple)
# Vous obtenez un fichier "SimbaseActivator" de ~1-2 MB

# Pour partager :
zip SimbaseActivator.zip SimbaseActivator
# Envoyez le fichier .zip par email ou cloud
```

### Sur Windows
```cmd
REM Après avoir compilé
create-portable-windows.bat

REM Choisir "O" pour créer un ZIP
REM Vous obtenez "SimbaseActivator-v2.0.0-Windows.zip"
REM Envoyez ce fichier .zip par email ou cloud
```

### Pour les personnes qui reçoivent l'app

**Mac** :
1. Dézipper le fichier
2. Double-clic sur "SimbaseActivator"
3. Si message "développeur non identifié" :
   - Clic-droit > Ouvrir
   - Cliquer "Ouvrir" dans la popup

**Windows** :
1. Dézipper le fichier
2. Double-clic sur "SimbaseActivator.exe"
3. Si message Windows Defender :
   - Cliquer "Informations complémentaires"
   - Cliquer "Exécuter quand même"

---

## ❓ Problèmes ?

### Mac : "Command not found: git"
```bash
# Installer Homebrew puis Git
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
brew install git
```

### Mac : "Command not found: cmake"
```bash
brew install cmake fltk curl
```

### Windows : "git n'est pas reconnu..."
- Installer Git depuis https://git-scm.com/download/win
- Redémarrer PowerShell

### Windows : "cmake n'est pas reconnu..."
- Installer CMake depuis https://cmake.org/download/
- Cocher "Add CMake to PATH"
- Redémarrer PowerShell

### L'application ne compile pas
**Mac** : Vérifiez que vous avez installé :
```bash
brew install cmake fltk curl
```

**Windows** : Vérifiez que vous avez :
- Visual Studio 2022 avec C++
- vcpkg avec fltk et curl installés

### Erreur "FLTK not found"
**Mac** :
```bash
brew install fltk
```

**Windows** :
```cmd
C:\vcpkg\vcpkg install fltk:x64-windows --recurse
```

---

## 📚 Documentation complète

- **Installation détaillée** : [INSTALLATION.md](INSTALLATION.md)
- **Guide complet** : [README.md](README.md)
- **Migration depuis Tauri** : [MIGRATION.md](MIGRATION.md)
- **Démarrage rapide** : [QUICKSTART.md](QUICKSTART.md)

---

## 💬 Support

**Email** : support@simbase.io
**Documentation API** : https://developer.simbase.com

---

**Fait ! Vous avez une app ultra-légère de 1-2 MB au lieu de 10-100 MB** 🎉
