# 📥 Installation et App Standalone

Guide complet pour cloner, compiler et créer une app standalone.

## 🔽 Étape 1 : Cloner le projet

### Sur Mac
```bash
# Ouvrir Terminal (Cmd+Espace, taper "Terminal")

# Aller dans votre dossier Documents
cd ~/Documents

# Cloner le projet
git clone https://github.com/dev-digitaldream/simbase_activator.git

# Aller dans le dossier
cd simbase_activator
```

### Sur Windows
```cmd
REM Ouvrir PowerShell ou CMD

REM Aller dans vos Documents
cd %USERPROFILE%\Documents

REM Cloner le projet
git clone https://github.com/dev-digitaldream/simbase_activator.git

REM Aller dans le dossier
cd simbase_activator
```

**Pas de Git installé ?**
- **Mac** : `brew install git` ou télécharger depuis https://git-scm.com
- **Windows** : Télécharger depuis https://git-scm.com

## 🛠️ Étape 2 : Installer les dépendances

### Sur Mac
```bash
# Installer Homebrew si nécessaire
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Installer les dépendances
brew install cmake fltk curl

# Vérifier l'installation
cmake --version
```

### Sur Windows
1. **Installer CMake** : https://cmake.org/download/ (Cocher "Add to PATH")
2. **Installer Visual Studio 2022 Community** : https://visualstudio.microsoft.com/downloads/
   - Sélectionner "Desktop development with C++"
3. **Installer vcpkg** :
   ```cmd
   cd C:\
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg integrate install
   ```
4. **Installer FLTK et libcurl** :
   ```cmd
   .\vcpkg install fltk:x64-windows curl:x64-windows
   ```

## 🔨 Étape 3 : Compiler l'application

### Sur Mac
```bash
# Méthode simple (script automatique)
./build.sh

# OU méthode manuelle
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
cd ..
```

### Sur Windows
```cmd
REM Méthode simple (script automatique)
build.bat

REM OU méthode manuelle
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
cd ..
```

## 🚀 Étape 4 : Tester l'application

### Sur Mac
```bash
./build/simbase_activator
```

### Sur Windows
```cmd
.\build\Release\simbase_activator.exe
```

L'application devrait s'ouvrir avec l'interface graphique !

## 📦 Étape 5 : Créer une App Standalone

### Option A : Exécutable Simple (Recommandé)

#### Sur Mac
```bash
# L'exécutable est déjà standalone
cp build/simbase_activator ~/Desktop/SimbaseActivator
chmod +x ~/Desktop/SimbaseActivator

# Double-clic sur "SimbaseActivator" sur votre Bureau pour lancer !
```

#### Sur Windows
```cmd
REM Copier l'exécutable sur le Bureau
copy build\Release\simbase_activator.exe %USERPROFILE%\Desktop\SimbaseActivator.exe

REM Double-clic sur "SimbaseActivator.exe" pour lancer !
```

**Note** : L'exécutable est déjà standalone, aucune DLL externe nécessaire (FLTK et curl sont liés statiquement).

### Option B : App Bundle macOS (Avancé)

Pour créer une vraie application macOS (.app) :

```bash
# Script de création d'app bundle
./create-app-bundle.sh
```

Le fichier `create-app-bundle.sh` sera créé automatiquement (voir ci-dessous).

### Option C : Installeur Windows (Avancé)

Pour créer un installeur MSI :

```cmd
REM Installer WiX Toolset d'abord
REM https://wixtoolset.org/releases/

REM Puis utiliser CMake CPack
cd build
cpack -G WIX
```

## 📤 Distribution

### Fichier unique à distribuer

**Mac** :
- Fichier : `SimbaseActivator` (~1-2 MB)
- Format : Exécutable Unix
- Compatible : macOS 10.13+

**Windows** :
- Fichier : `SimbaseActivator.exe` (~1-2 MB)
- Format : Exécutable Windows
- Compatible : Windows 10+

### Partager l'application

1. **Zipper l'exécutable** :
   ```bash
   # Mac
   zip SimbaseActivator.zip SimbaseActivator

   # Windows
   # Clic-droit > Envoyer vers > Dossier compressé
   ```

2. **Partager le fichier .zip** (< 2 MB) par email, cloud, etc.

3. **L'utilisateur final** :
   - Dézippe
   - Double-clic sur l'exécutable
   - C'est tout ! Aucune installation nécessaire

## 🔐 Signature de Code (Production)

### macOS (pour éviter le message "développeur non vérifié")

```bash
# Obtenir un certificat Apple Developer
# https://developer.apple.com/account/

# Signer l'app
codesign --force --deep --sign "Developer ID Application: Votre Nom" \
  build/simbase_activator

# Vérifier
codesign -v build/simbase_activator
```

### Windows (pour éviter SmartScreen)

```cmd
REM Obtenir un certificat de signature de code
REM https://docs.microsoft.com/en-us/windows/win32/seccrypto/cryptography-tools

REM Signer avec signtool
signtool sign /f certificat.pfx /p mot_de_passe /t http://timestamp.digicert.com build\Release\simbase_activator.exe
```

## 🆘 Problèmes courants

### "Impossible d'ouvrir car provenant d'un développeur non identifié" (Mac)

```bash
# Autoriser une fois
xattr -d com.apple.quarantine SimbaseActivator

# OU : Préférences Système > Sécurité > Autoriser
```

### "Windows a protégé votre PC" (Windows)

- Cliquer sur "Informations complémentaires"
- Puis "Exécuter quand même"
- (Ou signer le code avec un certificat - voir ci-dessus)

### Erreur "FLTK not found" lors du build

**Mac** :
```bash
brew install fltk
```

**Windows** :
```cmd
C:\vcpkg\vcpkg install fltk:x64-windows --recurse
```

### Erreur "Cannot find curl/curl.h"

**Mac** :
```bash
brew install curl
```

**Windows** :
```cmd
C:\vcpkg\vcpkg install curl:x64-windows --recurse
```

## 📊 Taille finale

| Plateforme | Taille | Notes |
|------------|--------|-------|
| macOS (Intel) | ~1.8 MB | Exécutable x86_64 |
| macOS (Apple Silicon) | ~1.5 MB | Exécutable ARM64 |
| macOS (Universal) | ~3.2 MB | Intel + ARM64 |
| Windows | ~1.2 MB | Exécutable x64 |

## 🎉 Résumé : De zéro à app standalone

```bash
# 1. Cloner
git clone https://github.com/dev-digitaldream/simbase_activator.git
cd simbase_activator

# 2. Installer dépendances (une seule fois)
brew install cmake fltk curl  # Mac
# OU suivre les instructions Windows ci-dessus

# 3. Compiler
./build.sh  # Mac
# OU build.bat sur Windows

# 4. Copier sur le Bureau
cp build/simbase_activator ~/Desktop/SimbaseActivator  # Mac
# OU copy build\Release\simbase_activator.exe %USERPROFILE%\Desktop\  # Windows

# 5. Double-clic et c'est parti ! 🚀
```

---

**Questions ?** Consultez le [README.md](README.md) ou ouvrez une issue.
