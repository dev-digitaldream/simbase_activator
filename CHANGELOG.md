# Changelog

## [2.0.0] - 2024-11-05

### 🎉 Réécriture complète en C++

#### Ajouté
- Application C++ native avec FLTK pour interface graphique ultra-légère
- Client HTTP avec libcurl pour appels API Simbase
- Parser CSV personnalisé sans dépendances externes
- Support complet Windows et macOS
- Scripts de build automatiques (`build.sh`, `build.bat`)
- Mode simulation (dry-run) pour tester sans appels API réels
- Export des résultats en CSV
- Journal en temps réel du traitement
- Interface graphique intuitive avec prévisualisation CSV

#### Changé
- Migration de Tauri (Rust + HTML/JS) vers C++ pur
- Réduction de la taille de l'application : ~10 MB → ~1-2 MB
- Suppression de la dépendance Node.js
- Suppression de la dépendance Rust
- Amélioration du temps de démarrage (instantané)

#### Amélioré
- Performance accrue grâce au C++ natif
- Consommation mémoire réduite
- Pas de runtime externe requis
- Code source plus simple et auditable

#### Technique
- Langage : C++17
- GUI : FLTK 1.3+
- HTTP : libcurl 7.0+
- Build : CMake 3.15+
- Taille binaire : ~1-2 MB (Release)

---

## [1.0.0] - 2024-11-04

### Version Tauri initiale

#### Fonctionnalités
- Application Tauri (Rust + HTML/JS)
- Support macOS et Windows
- Import CSV et traitement par lot
- Appels API Simbase v1 et v2
- Interface web dans une fenêtre native
- ~10 MB de taille

