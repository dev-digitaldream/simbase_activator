#!/bin/bash

# Script pour nettoyer l'ancien code Tauri (optionnel)

echo "🧹 Nettoyage des fichiers Tauri"
echo "================================"
echo ""
echo "Ce script va supprimer les fichiers de l'ancienne version Tauri."
echo "⚠️  ATTENTION: Cette action est irréversible!"
echo ""
read -p "Voulez-vous continuer? (y/N) " -n 1 -r
echo ""

if [[ ! $REPLY =~ ^[Yy]$ ]]; then
    echo "❌ Annulé"
    exit 1
fi

echo "🗑️  Suppression des fichiers Tauri..."

# Sauvegarder src/index.html comme référence
if [ -f "src/index.html" ]; then
    mkdir -p backup
    cp src/index.html backup/index.html.backup
    echo "✅ Sauvegarde de src/index.html dans backup/"
fi

# Supprimer les fichiers Node.js
rm -rf node_modules/
rm -f package.json package-lock.json

# Supprimer les fichiers Tauri
rm -rf src-tauri/
rm -rf src-tauri-backup/

# Supprimer les fichiers frontend
rm -rf src/

echo ""
echo "✅ Nettoyage terminé!"
echo ""
echo "Fichiers conservés:"
echo "  - Nouveau code C++ (src/)"
echo "  - CMakeLists.txt"
echo "  - Scripts de build"
echo "  - Documentation"
echo ""
echo "Fichiers supprimés:"
echo "  - node_modules/"
echo "  - package.json"
echo "  - src-tauri/"
echo "  - Ancien src/ (HTML/JS)"
echo ""
echo "📍 Une sauvegarde de l'ancien index.html est dans backup/ si nécessaire"
echo ""

