# 🚀 SCP Client for macOS

Un client **SCP/SFTP** simple et moderne pour macOS - l'alternative à WinSCP.

![macOS](https://img.shields.io/badge/macOS-13.0+-blue)
![Swift](https://img.shields.io/badge/Swift-5.9-orange)
![License](https://img.shields.io/badge/License-MIT-green)

<div align="center">
  <img src="https://img.shields.io/badge/platform-macOS-lightgrey" />
  <img src="https://img.shields.io/badge/architecture-x86__64%20%7C%20arm64-blue" />
</div>

---

## ✨ Fonctionnalités

- 🔐 **Connexions SSH sécurisées**
  - Authentification par mot de passe
  - Authentification par clé privée (RSA, Ed25519)
  - Support des passphrases

- 📁 **Explorateur de fichiers intuitif**
  - Navigation facile (double-clic, boutons)
  - Vue en tableau avec tri
  - Icônes par type de fichier
  - Informations détaillées (taille, permissions, date)

- ⬆️⬇️ **Transferts simplifiés**
  - **Drag & drop** pour uploader
  - Téléchargement en un clic
  - Barre de progression en temps réel
  - Vitesse et temps restant affichés
  - Transferts multiples simultanés

- ⭐ **Gestion des connexions**
  - Sauvegarde des favoris
  - Historique des connexions
  - Édition et suppression faciles

- 🎨 **Interface native macOS**
  - Design moderne avec SwiftUI
  - Support mode clair/sombre
  - Raccourcis clavier
  - Sidebar responsive

## 📸 Aperçu

```
┌─────────────────────────────────────────────────────┐
│  SCP Client                                    ⚡    │
├──────────┬──────────────────────────────────────────┤
│          │  /home/user/documents         📁+ ↻     │
│ Favoris  ├──────────────────────────────────────────┤
│          │                                          │
│ 🔑 Dev   │  📁 projects/          2.4 MB           │
│ Server   │  📄 readme.md          12 KB            │
│          │  🖼️ image.png          850 KB           │
│ 🔐 Prod  │  📦 archive.zip        5.2 MB           │
│ Server   │                                          │
│          ├──────────────────────────────────────────┤
│  + New   │  ⬆️ document.pdf  ████████░░  85%       │
│          │  → /remote/docs/  1.2 MB/s  5s restant  │
└──────────┴──────────────────────────────────────────┘
```

## 🏗️ Architecture technique

### Backend (C++ / libssh2)
- **SCPSession.cpp** : Gestion SSH/SCP bas niveau
- Support SFTP complet
- Transferts avec progression
- Gestion robuste des erreurs

### Bridge (Objective-C++)
- **SCPSessionBridge.mm** : Pont entre C++ et Swift
- Callbacks asynchrones
- Conversion de types

### Frontend (Swift / SwiftUI)
- **Interface native** macOS 13+
- Architecture MVVM
- Services réutilisables
- Gestion d'état avec Combine

```
┌─────────────────────────────────────────┐
│           SwiftUI Views                 │
│  (ContentView, FileExplorer, etc.)      │
└─────────────┬───────────────────────────┘
              │
┌─────────────▼───────────────────────────┐
│      Services & ViewModels              │
│  (ConnectionService, ConnectionManager) │
└─────────────┬───────────────────────────┘
              │
┌─────────────▼───────────────────────────┐
│      Objective-C++ Bridge               │
│        (SCPSessionBridge)               │
└─────────────┬───────────────────────────┘
              │
┌─────────────▼───────────────────────────┐
│         C++ Core (libssh2)              │
│          (SCPSession)                   │
└─────────────────────────────────────────┘
```

## 📦 Installation

### Prérequis

- **macOS 13.0+** (Ventura ou supérieur)
- **Xcode 15.0+** et Command Line Tools
- **Homebrew** (gestionnaire de paquets)

### Installation rapide

```bash
# 1. Cloner le repo
git clone https://github.com/user/scp-client-macos.git
cd scp-client-macos

# 2. Installer les dépendances
brew install libssh2 cmake pkg-config

# 3. Compiler
./build.sh

# 4. Lancer
.build/release/SCPClient
```

### Créer un .app

```bash
# Build et package
./build.sh
./package-app.sh

# Lancer l'app
open build/SCPClient.app
```

Pour plus de détails, voir **[INSTALL.md](INSTALL.md)**

## 🚀 Utilisation

### Première connexion

1. Cliquer sur **"Nouvelle connexion"**
2. Remplir les informations :
   ```
   Nom : Mon serveur
   Hôte : 192.168.1.100
   Port : 22
   Username : admin
   Auth : Mot de passe (ou clé privée)
   ```
3. Enregistrer et connecter !

### Upload de fichiers

**Méthode 1** : Drag & drop depuis le Finder
**Méthode 2** : Menu contextuel → Uploader

### Download de fichiers

Clic droit → **Télécharger** → Choisir la destination

### Raccourcis clavier

| Raccourci | Action |
|-----------|--------|
| `⌘N` | Nouvelle connexion |
| `⌘R` | Actualiser |
| `⌘W` | Fermer fenêtre |
| `⌘Q` | Quitter |

Voir **[USAGE.md](USAGE.md)** pour le guide complet.

## 🔐 Sécurité

✅ **Connexions chiffrées** via SSH/TLS
✅ **Pas de stockage** des mots de passe en clair
✅ **Vérification** des clés d'hôtes
✅ **Support** des clés privées protégées
✅ **Code open-source** auditable

## 🛠️ Développement

### Structure du projet

```
scp-client-macos/
├── SCPClient/
│   ├── Sources/
│   │   ├── Models/              # Modèles Swift
│   │   ├── Views/               # Interfaces SwiftUI
│   │   ├── ViewModels/          # Logique présentation
│   │   ├── Services/            # Services (SSH, connexion)
│   │   └── Utils/               # Utilitaires
│   ├── Resources/               # Assets, icônes
│   └── Supporting Files/        # Info.plist
├── CMakeLists.txt               # Config CMake (C++)
├── Package.swift                # Swift Package Manager
├── build.sh                     # Script de build
└── README.md
```

### Compiler en mode debug

```bash
swift build
.build/debug/SCPClient
```

### Tests

```bash
swift test
```

### Contribuer

1. Fork le projet
2. Créer une branche (`git checkout -b feature/AmazingFeature`)
3. Commit (`git commit -m 'Add AmazingFeature'`)
4. Push (`git push origin feature/AmazingFeature`)
5. Ouvrir une Pull Request

## 🐛 Résolution de problèmes

### L'app ne compile pas

```bash
# Vérifier les dépendances
brew list libssh2 cmake

# Réinstaller si nécessaire
brew reinstall libssh2
```

### Erreur "Connection refused"

- Vérifier que le serveur SSH est actif
- Vérifier le port (22 par défaut)
- Tester avec `ssh user@host` en terminal

### Permissions refusées

```bash
# Vérifier les permissions de votre clé SSH
chmod 600 ~/.ssh/id_rsa
```

## 📚 Documentation

- **[INSTALL.md](INSTALL.md)** - Guide d'installation détaillé
- **[USAGE.md](USAGE.md)** - Guide d'utilisation complet
- **[LICENSE](LICENSE)** - Licence MIT

## 🗺️ Roadmap

- [x] Connexion SSH/SCP basique
- [x] Upload/Download avec progression
- [x] Gestion des favoris
- [x] Interface SwiftUI moderne
- [ ] Renommage de fichiers
- [ ] Éditeur de texte intégré
- [ ] Synchronisation de dossiers
- [ ] Mode batch pour scripts
- [ ] Support SFTP étendu
- [ ] Bookmarks et recherche

## 🙏 Remerciements

- **libssh2** - Bibliothèque SSH
- **SwiftUI** - Framework UI d'Apple
- **Communauté open-source** macOS

## 📄 Licence

Ce projet est sous licence **MIT**. Voir [LICENSE](LICENSE) pour plus de détails.

## 📧 Contact

- **Issues** : [GitHub Issues](https://github.com/user/scp-client-macos/issues)
- **Discussions** : [GitHub Discussions](https://github.com/user/scp-client-macos/discussions)

---

<div align="center">
  <p>Fait avec ❤️ pour la communauté macOS</p>
  <p>⭐ Si ce projet vous plaît, donnez-lui une étoile !</p>
</div>
