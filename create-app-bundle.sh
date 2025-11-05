#!/bin/bash

# Script pour créer une vraie application macOS (.app bundle)

echo "🎁 Création d'une App Bundle macOS"
echo "==================================="

APP_NAME="Simbase Activator"
BUNDLE_NAME="SimbaseActivator.app"
VERSION="2.0.0"
IDENTIFIER="com.simbase.activator"

# Vérifier que le build existe
if [ ! -f "build/simbase_activator" ]; then
    echo "❌ Erreur: build/simbase_activator n'existe pas"
    echo "Compilez d'abord avec ./build.sh"
    exit 1
fi

echo "📦 Création de la structure .app..."

# Créer la structure
mkdir -p "$BUNDLE_NAME/Contents/MacOS"
mkdir -p "$BUNDLE_NAME/Contents/Resources"

# Copier l'exécutable
cp build/simbase_activator "$BUNDLE_NAME/Contents/MacOS/SimbaseActivator"
chmod +x "$BUNDLE_NAME/Contents/MacOS/SimbaseActivator"

# Créer Info.plist
cat > "$BUNDLE_NAME/Contents/Info.plist" << EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleExecutable</key>
    <string>SimbaseActivator</string>
    <key>CFBundleIdentifier</key>
    <string>$IDENTIFIER</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>$APP_NAME</string>
    <key>CFBundleDisplayName</key>
    <string>$APP_NAME</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>$VERSION</string>
    <key>CFBundleVersion</key>
    <string>1</string>
    <key>LSMinimumSystemVersion</key>
    <string>10.13</string>
    <key>NSHighResolutionCapable</key>
    <true/>
    <key>NSHumanReadableCopyright</key>
    <string>Copyright © 2024 Mohammed. All rights reserved.</string>
    <key>NSPrincipalClass</key>
    <string>NSApplication</string>
</dict>
</plist>
EOF

# Créer une icône basique (optionnel - nécessite ImageMagick)
if command -v convert &> /dev/null; then
    echo "🎨 Création d'une icône..."
    convert -size 512x512 xc:blue -fill white -gravity center \
        -pointsize 120 -annotate +0-20 "SIM" \
        -pointsize 60 -annotate +0+60 "BASE" \
        /tmp/icon.png 2>/dev/null

    if [ -f /tmp/icon.png ]; then
        mkdir -p "$BUNDLE_NAME/Contents/Resources/icon.iconset"
        sips -z 16 16     /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_16x16.png" 2>/dev/null
        sips -z 32 32     /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_16x16@2x.png" 2>/dev/null
        sips -z 32 32     /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_32x32.png" 2>/dev/null
        sips -z 64 64     /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_32x32@2x.png" 2>/dev/null
        sips -z 128 128   /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_128x128.png" 2>/dev/null
        sips -z 256 256   /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_128x128@2x.png" 2>/dev/null
        sips -z 256 256   /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_256x256.png" 2>/dev/null
        sips -z 512 512   /tmp/icon.png --out "$BUNDLE_NAME/Contents/Resources/icon.iconset/icon_256x256@2x.png" 2>/dev/null

        iconutil -c icns "$BUNDLE_NAME/Contents/Resources/icon.iconset" -o "$BUNDLE_NAME/Contents/Resources/AppIcon.icns" 2>/dev/null
        rm -rf "$BUNDLE_NAME/Contents/Resources/icon.iconset"
        rm /tmp/icon.png

        # Ajouter l'icône dans Info.plist
        plutil -replace CFBundleIconFile -string "AppIcon" "$BUNDLE_NAME/Contents/Info.plist" 2>/dev/null
    fi
fi

echo ""
echo "✅ App Bundle créée avec succès!"
echo ""
echo "📍 Emplacement: ./$BUNDLE_NAME"
echo "📊 Taille: $(du -sh "$BUNDLE_NAME" | cut -f1)"
echo ""
echo "🚀 Pour lancer:"
echo "   open \"$BUNDLE_NAME\""
echo ""
echo "📤 Pour distribuer:"
echo "   1. Créer un DMG:"
echo "      hdiutil create -volname \"$APP_NAME\" -srcfolder \"$BUNDLE_NAME\" -ov -format UDZO SimbaseActivator.dmg"
echo ""
echo "   2. OU créer un ZIP:"
echo "      zip -r SimbaseActivator.zip \"$BUNDLE_NAME\""
echo ""
echo "💡 Conseil: Pour éviter le message 'développeur non vérifié':"
echo "   codesign --force --deep --sign - \"$BUNDLE_NAME\""
echo ""
