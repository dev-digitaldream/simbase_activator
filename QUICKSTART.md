# ⚡ Démarrage rapide - 2 minutes !

## 🎯 Objectif
Compiler une app desktop **C++ native ultra-légère** pour activer vos SIM Simbase en lot.

## 🚀 Étapes

### 1️⃣ Installer les dépendances

#### macOS
```bash
brew install cmake fltk curl
```

#### Windows
1. Téléchargez et installez [CMake](https://cmake.org/download/)
2. Installez [Visual Studio 2022 Community](https://visualstudio.microsoft.com/)
3. Installez vcpkg :
   ```cmd
   git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
   cd C:\vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg install fltk:x64-windows curl:x64-windows
   ```

### 2️⃣ Compiler l'application

#### Méthode automatique (recommandé)

**macOS/Linux** :
```bash
./build.sh
```

**Windows** :
```cmd
build.bat
```

#### Méthode manuelle

**macOS/Linux** :
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

**Windows** :
```cmd
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### 3️⃣ Lancer l'application

**macOS/Linux** :
```bash
./build/simbase_activator
```

**Windows** :
```cmd
.\build\Release\simbase_activator.exe
```

## 🎉 C'est fini !

Vous avez maintenant :
- ✅ Une app **ultra-légère** (~1-2 MB)
- ✅ **Démarrage instantané** (pas de runtime)
- ✅ **Performance native** C++
- ✅ Compatible **macOS et Windows**
- ✅ **Aucune dépendance** runtime

## 🆘 Problème ?

### "CMake not found"

**macOS** :
```bash
brew install cmake
```

**Windows** : Téléchargez depuis https://cmake.org/download/

### "FLTK not found"

**macOS** :
```bash
brew install fltk
```

**Windows** :
```cmd
C:\vcpkg\vcpkg install fltk:x64-windows
```

### Erreur de compilation ?

Vérifiez que vous avez :
- CMake 3.15+
- FLTK 1.3+
- libcurl 7.0+
- Compilateur C++17 (GCC 7+, Clang 5+, MSVC 2017+)

### Build trop lent ?

La première compilation peut prendre 2-5 minutes. Les builds suivants sont quasi-instantanés (< 10 secondes).

---

**Next** : Lisez `README.md` pour plus de détails et `MIGRATION.md` si vous migrez depuis Tauri.
