# 🚀 Simbase Activator - Application Desktop C++

Application **C++ native ultra-légère** pour la gestion en lot de cartes SIM Simbase.
Compatible **macOS** et **Windows**.

---

## ⚡ Démarrage ultra-rapide (3 commandes)

### Sur Mac
```bash
git clone https://github.com/dev-digitaldream/simbase_activator.git
cd simbase_activator
./build.sh && ./build/simbase_activator
```

### Sur Windows
```cmd
git clone https://github.com/dev-digitaldream/simbase_activator.git
cd simbase_activator
build.bat
.\build\Release\simbase_activator.exe
```

**📚 Guide complet** : Voir [INSTALLATION.md](INSTALLATION.md) pour les instructions détaillées

---

## ✨ Avantages de l'app C++ native

- ✅ **Ultra-léger** : ~500 KB - 2 MB (vs ~10 MB Tauri, 100+ MB Electron)
- ✅ **Performance native** : C++ pur, zero overhead
- ✅ **Pas de runtime** : Pas de Node.js, pas de Rust, juste C++
- ✅ **Interface native** : FLTK pour une GUI légère et rapide
- ✅ **Sécurisé** : Clé API jamais exposée, stockée en mémoire uniquement
- ✅ **Cross-platform** : Windows et macOS avec le même code source
- ✅ **Démarrage instantané** : Pas de temps de chargement

## 🏗️ Architecture Technique

- **Langage** : C++17
- **GUI** : FLTK (Fast Light Toolkit) - ultra-léger
- **HTTP** : libcurl - standard industrie
- **Build** : CMake - cross-platform
- **Taille finale** : < 2 MB (compilé en mode Release)

## 📦 Prérequis

### macOS
```bash
# Installer Homebrew si nécessaire
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Installer les dépendances
brew install cmake fltk curl

# Ou laisser le script d'installation le faire automatiquement
```

### Windows
1. Installer [CMake](https://cmake.org/download/) (version 3.15+)
2. Installer [Visual Studio 2022 Community](https://visualstudio.microsoft.com/downloads/) avec:
   - Desktop development with C++
   - C++ CMake tools for Windows
3. Installer [vcpkg](https://vcpkg.io/en/getting-started.html):
   ```cmd
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg integrate install
   ```
4. Installer les dépendances avec vcpkg:
   ```cmd
   .\vcpkg install fltk:x64-windows curl:x64-windows
   ```

### Linux (optionnel)
```bash
sudo apt-get update
sudo apt-get install cmake libfltk1.3-dev libcurl4-openssl-dev build-essential
```

## 🛠️ Compilation

### Méthode rapide (scripts automatiques)

#### macOS/Linux
```bash
./build.sh
```

#### Windows
```cmd
build.bat
```

### Méthode manuelle (plus de contrôle)

#### macOS/Linux
```bash
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

#### Windows
```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

## 🚀 Exécution

### macOS/Linux
```bash
./build/simbase_activator
```

### Windows
```cmd
.\build\Release\simbase_activator.exe
```

## 📦 Créer une App Standalone (Distribuer à d'autres)

### Méthode Simple : Script Automatique

#### macOS/Linux
```bash
# Crée automatiquement l'app standalone
./create-standalone.sh

# Vous aurez le choix entre :
# 1. Exécutable simple (~1-2 MB)
# 2. App Bundle macOS (.app)
# 3. Image disque macOS (.dmg)
```

#### Windows
```cmd
REM Crée une application portable
create-portable-windows.bat

REM Résultat : Dossier "SimbaseActivator-Portable"
REM Contient l'exe + README + exemple CSV
```

### Méthode Manuelle : Copier l'exécutable

#### macOS
```bash
# Copier sur le Bureau
cp build/simbase_activator ~/Desktop/SimbaseActivator
chmod +x ~/Desktop/SimbaseActivator

# Pour distribuer : créer un ZIP
zip SimbaseActivator.zip ~/Desktop/SimbaseActivator
```

#### Windows
```cmd
REM Copier sur le Bureau
copy build\Release\simbase_activator.exe %USERPROFILE%\Desktop\SimbaseActivator.exe

REM Pour distribuer : Clic-droit > Envoyer vers > Dossier compressé
```

### 💡 L'exécutable est 100% standalone
- ✅ **Aucune installation** nécessaire
- ✅ **Aucune DLL** externe requise
- ✅ **Taille** : ~1-2 MB
- ✅ **Distribution** : Simple fichier ZIP
- ✅ **Utilisation** : Double-clic et c'est parti !

**📚 Guide détaillé** : Voir [INSTALLATION.md](INSTALLATION.md) pour plus d'options (DMG, MSI, etc.)

## 📂 Structure du projet

```
simbase_activator/
├── CMakeLists.txt           # Configuration CMake
├── build.sh                 # Script de build macOS/Linux
├── build.bat                # Script de build Windows
├── Info.plist              # Configuration macOS bundle
├── src/
│   ├── main.cpp            # Point d'entrée
│   ├── gui/
│   │   ├── main_window.h   # Interface graphique
│   │   └── main_window.cpp
│   └── core/
│       ├── csv_parser.h    # Parser CSV
│       ├── csv_parser.cpp
│       ├── api_client.h    # Client HTTP API
│       ├── api_client.cpp
│       ├── processor.h     # Logique métier
│       └── processor.cpp
└── third_party/            # Bibliothèques header-only
```

## 🎯 Fonctionnalités

1. **Vérification automatique** du statut de chaque SIM
2. **Activation intelligente** (uniquement si `state = "disabled"`)
3. **Renommage** des SIM (même déjà activées)
4. **Validation ICCID** (format 19-20 chiffres)
5. **Export CSV** des résultats
6. **Interface native** macOS/Windows

## 🔐 Sécurité

- La clé API est stockée uniquement en mémoire (jamais sur disque)
- Appels API directs via libcurl avec TLS/SSL
- Aucune donnée envoyée à des serveurs tiers
- Communication sécurisée avec l'API Simbase
- Code source auditable et compilé localement

## 📋 Format CSV

```csv
iccid,device_name
8944538532071068732,Capteur A1
8944538532071042174,Dispositif B2
```

## 🎨 Interface utilisateur

L'application offre une interface graphique native simple et intuitive :

- **Configuration API** : URL, version (v1/v2), type d'authentification
- **Import CSV** : Sélection de fichier avec prévisualisation
- **Mode simulation** : Tester sans faire d'appels API réels
- **Journal en temps réel** : Voir la progression du traitement
- **Export résultats** : Sauvegarder les résultats en CSV

## 🔧 Développement

### Structure du code

- **`src/core/`** : Logique métier indépendante de l'UI
  - `csv_parser` : Parsing et génération de CSV
  - `api_client` : Client HTTP pour l'API Simbase
  - `processor` : Orchestration du traitement des SIM

- **`src/gui/`** : Interface graphique FLTK
  - `main_window` : Fenêtre principale et interactions utilisateur

### Compilation en mode Debug

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

### Tests

Les tests peuvent être ajoutés en utilisant Google Test ou Catch2. Pour l'instant, le projet est fonctionnel et prêt à l'emploi.

## 📊 Comparaison de taille

| Version | Taille | Runtime requis | Démarrage |
|---------|--------|----------------|-----------|
| **C++ (cette version)** | ~1-2 MB | Aucun | Instantané |
| Tauri (ancienne) | ~10 MB | WebView natif | Rapide |
| Electron | ~100+ MB | Node.js + Chromium | Lent |

## 🆘 Support

- Documentation API : https://developer.simbase.com
- Issues : Contactez support@simbase.io

## 📜 License

MIT License - Copyright (c) 2024 Mohammed

---

**Version** : 2.0.0
**Langage** : C++17
**GUI** : FLTK 1.3+
**HTTP** : libcurl 7.0+
**Build** : CMake 3.15+
