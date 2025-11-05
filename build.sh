#!/bin/bash

# Script de build pour macOS/Linux

echo "🚀 Simbase Activator - Build Script"
echo "===================================="

# Vérifier les dépendances
echo "📦 Vérification des dépendances..."

# Vérifier CMake
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake n'est pas installé. Installez-le avec: brew install cmake"
    exit 1
fi

# Vérifier FLTK
if ! pkg-config --exists fltk 2>/dev/null; then
    echo "⚠️  FLTK n'est pas installé. Installation..."
    if [[ "$OSTYPE" == "darwin"* ]]; then
        brew install fltk
    elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
        sudo apt-get install libfltk1.3-dev
    fi
fi

# Vérifier libcurl
if ! pkg-config --exists libcurl 2>/dev/null; then
    echo "⚠️  libcurl n'est pas installé. Installation..."
    if [[ "$OSTYPE" == "darwin"* ]]; then
        brew install curl
    elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
        sudo apt-get install libcurl4-openssl-dev
    fi
fi

echo "✅ Dépendances vérifiées"

# Créer le dossier build
echo "📁 Création du dossier build..."
mkdir -p build
cd build

# Configurer avec CMake
echo "⚙️  Configuration CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Compiler
echo "🔨 Compilation..."
cmake --build . --config Release

# Vérifier le succès
if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Build réussi!"
    echo "📍 Exécutable: ./build/simbase_activator"
    echo ""
    echo "Pour lancer l'application:"
    echo "  ./build/simbase_activator"
else
    echo "❌ Erreur de compilation"
    exit 1
fi
