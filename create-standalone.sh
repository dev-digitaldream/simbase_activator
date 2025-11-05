#!/bin/bash

# Script universel pour créer une app standalone
# Détecte automatiquement macOS ou Linux

echo "🎁 Création d'une App Standalone"
echo "================================"
echo ""

# Détecter l'OS
if [[ "$OSTYPE" == "darwin"* ]]; then
    OS="macOS"
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    OS="Linux"
else
    echo "❌ OS non supporté: $OSTYPE"
    exit 1
fi

echo "🖥️  Système détecté: $OS"
echo ""

# Vérifier que le build existe
if [ ! -f "build/simbase_activator" ]; then
    echo "❌ Erreur: L'exécutable n'existe pas"
    echo ""
    echo "Veuillez compiler d'abord:"
    echo "  ./build.sh"
    exit 1
fi

# Demander le type de package
echo "Quel type de package voulez-vous créer?"
echo ""
if [[ "$OS" == "macOS" ]]; then
    echo "  1) Exécutable simple (recommandé)"
    echo "  2) Application Bundle (.app)"
    echo "  3) Image disque (.dmg)"
else
    echo "  1) Exécutable simple (recommandé)"
    echo "  2) Archive tar.gz"
    echo "  3) Package AppImage (nécessite appimagetool)"
fi
echo ""
read -p "Votre choix (1-3): " choice

case $choice in
    1)
        # Exécutable simple
        echo ""
        echo "📦 Création de l'exécutable standalone..."

        OUTPUT="SimbaseActivator"
        cp build/simbase_activator "$OUTPUT"
        chmod +x "$OUTPUT"

        echo ""
        echo "✅ Exécutable créé: $OUTPUT"
        echo "📊 Taille: $(du -sh "$OUTPUT" | cut -f1)"
        echo ""
        echo "🚀 Pour lancer:"
        echo "   ./$OUTPUT"
        echo ""
        echo "📤 Pour distribuer:"
        echo "   zip SimbaseActivator.zip $OUTPUT"
        ;;

    2)
        if [[ "$OS" == "macOS" ]]; then
            # App Bundle macOS
            echo ""
            echo "📦 Création de l'App Bundle macOS..."
            ./create-app-bundle.sh
        else
            # Archive Linux
            echo ""
            echo "📦 Création de l'archive tar.gz..."

            mkdir -p SimbaseActivator
            cp build/simbase_activator SimbaseActivator/
            chmod +x SimbaseActivator/simbase_activator

            if [ -f "example.csv" ]; then
                cp example.csv SimbaseActivator/
            fi

            cat > SimbaseActivator/README.txt << EOF
Simbase Activator - Application Linux
=====================================

VERSION: 2.0.0

UTILISATION:
-----------
./simbase_activator

DÉPENDANCES:
-----------
- FLTK 1.3+
- libcurl

Pour installer sur Debian/Ubuntu:
sudo apt-get install libfltk1.3 libcurl4

SUPPORT:
-------
https://developer.simbase.com
support@simbase.io
EOF

            tar czf SimbaseActivator-Linux.tar.gz SimbaseActivator/
            rm -rf SimbaseActivator/

            echo ""
            echo "✅ Archive créée: SimbaseActivator-Linux.tar.gz"
            echo "📊 Taille: $(du -sh SimbaseActivator-Linux.tar.gz | cut -f1)"
        fi
        ;;

    3)
        if [[ "$OS" == "macOS" ]]; then
            # DMG macOS
            echo ""
            echo "📦 Création de l'image disque .dmg..."

            # Créer d'abord l'app bundle
            ./create-app-bundle.sh

            if [ -d "SimbaseActivator.app" ]; then
                hdiutil create -volname "Simbase Activator" \
                    -srcfolder "SimbaseActivator.app" \
                    -ov -format UDZO \
                    SimbaseActivator.dmg

                echo ""
                echo "✅ DMG créé: SimbaseActivator.dmg"
                echo "📊 Taille: $(du -sh SimbaseActivator.dmg | cut -f1)"
            else
                echo "❌ Erreur: Impossible de créer l'app bundle"
                exit 1
            fi
        else
            # AppImage Linux
            echo ""
            echo "📦 Création de l'AppImage..."

            if ! command -v appimagetool &> /dev/null; then
                echo "❌ appimagetool n'est pas installé"
                echo ""
                echo "Pour installer:"
                echo "  wget https://github.com/AppImage/AppImageKit/releases/download/continuous/appimagetool-x86_64.AppImage"
                echo "  chmod +x appimagetool-x86_64.AppImage"
                exit 1
            fi

            # Créer la structure AppDir
            mkdir -p SimbaseActivator.AppDir/usr/bin
            cp build/simbase_activator SimbaseActivator.AppDir/usr/bin/

            cat > SimbaseActivator.AppDir/AppRun << 'EOF'
#!/bin/bash
APPDIR="$(dirname "$(readlink -f "$0")")"
exec "$APPDIR/usr/bin/simbase_activator" "$@"
EOF
            chmod +x SimbaseActivator.AppDir/AppRun

            cat > SimbaseActivator.AppDir/simbase-activator.desktop << EOF
[Desktop Entry]
Name=Simbase Activator
Exec=simbase_activator
Icon=simbase-activator
Type=Application
Categories=Utility;
EOF

            # Créer une icône simple (nécessite ImageMagick)
            if command -v convert &> /dev/null; then
                convert -size 256x256 xc:blue -fill white -gravity center \
                    -pointsize 80 -annotate +0-10 "SIM" \
                    -pointsize 40 -annotate +0+40 "BASE" \
                    SimbaseActivator.AppDir/simbase-activator.png
            fi

            appimagetool SimbaseActivator.AppDir SimbaseActivator.AppImage
            rm -rf SimbaseActivator.AppDir

            echo ""
            echo "✅ AppImage créé: SimbaseActivator.AppImage"
            echo "📊 Taille: $(du -sh SimbaseActivator.AppImage | cut -f1)"
        fi
        ;;

    *)
        echo "❌ Choix invalide"
        exit 1
        ;;
esac

echo ""
echo "🎉 Terminé!"
echo ""
