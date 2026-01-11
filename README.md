# CHIP-8 Emulator

Un émulateur CHIP-8 écrit en C utilisant SDL2 pour l'affichage graphique, le clavier et le son.

## Description

CHIP-8 est un langage de programmation interprété développé dans les années 1970 pour faciliter le développement de jeux vidéo sur les micro-ordinateurs de l'époque. Cet émulateur permet d'exécuter des programmes et jeux CHIP-8 sur des systèmes modernes.

## Caractéristiques

- ✅ Émulation complète du processeur CHIP-8
- ✅ Affichage graphique via SDL2 (64x32 pixels)
- ✅ Support du clavier
- ✅ Support du son (beeper)
- ✅ Tous les tests de ROM sont fonctionnels
- ✅ Timers de delay et de son implémentés

## Structure du Projet

```
chip8workspace/
├── chip8/
│   ├── main.c              # Point d'entrée du programme
│   ├── processor.c         # Implémentation du processeur CHIP-8
│   ├── ram.c              # Gestion de la mémoire
│   ├── include/
│   │   ├── processor.h    # En-têtes du processeur
│   │   └── ram.h          # En-têtes de la RAM
│   ├── lib/
│   │   ├── display/       # Module d'affichage
│   │   ├── keyboard/      # Module de gestion du clavier
│   │   ├── speaker/       # Module de gestion du son
│   │   └── misc/          # Utilitaires (debug, erreurs)
│   └── *.ch8              # ROMs de test et jeux
├── build-Debug/           # Fichiers de build
├── Makefile              # Fichier de build
└── compile_commands.json # Configuration pour les outils de développement
```

## Prérequis

- Compilateur C (GCC ou Clang)
- SDL2 (pour l'affichage, le clavier et le son)
- Make

## Installation

### Installation de SDL2

**Sur Ubuntu/Debian :**
```bash
sudo apt-get install libsdl2-dev
```

**Sur macOS :**
```bash
brew install sdl2
```

**Sur Windows :**
Téléchargez SDL2 depuis [libsdl.org](https://www.libsdl.org/download-2.0.php)

## Compilation

```bash
make
```

Le binaire sera généré dans le dossier `build-Debug/bin/`.

## Utilisation

Modifiez le fichier [chip8/main.c](chip8/main.c) pour charger la ROM souhaitée :

```c
struct ram * rom = ouvrir_rom("chip8/pong.ch8", ramTest);
```

ROMs disponibles :
- `ibm.ch8` - Test de base
- `pong.ch8` - Jeu Pong
- `clavier.ch8` - Test du clavier
- `beep.ch8` - Test du son
- `quirks.ch8` - Test des quirks
- `flags.ch8` - Test des flags

Puis lancez l'émulateur :
```bash
./build-Debug/bin/chip8
```

## Architecture

### Composants principaux

1. **Processeur** (`processor.c/h`)
   - Fetch-Decode-Execute cycle
   - Registres V0-VF
   - Index register (I)
   - Program counter (PC)
   - Stack pointer (SP)
   - Timers (DT, ST)

2. **RAM** (`ram.c/h`)
   - 4KB de mémoire
   - Chargement des ROMs
   - Fontset CHIP-8

3. **Display** (`lib/display/`)
   - Résolution 64x32
   - Sprites 8xN pixels
   - Mise à jour via SDL2

4. **Keyboard** (`lib/keyboard/`)
   - Mapping du clavier hexadécimal (0-F)

5. **Speaker** (`lib/speaker/`)
   - Génération de son (beep)

## Tests

Tous les tests des ROMs sont fonctionnels, incluant :
- Tests de base (IBM logo)
- Tests des quirks
- Tests du clavier
- Tests du son
- Tests des flags

## Licence

Ce projet est un projet éducatif d'émulation CHIP-8.

## Ressources

- [CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [CHIP-8 Wikipedia](https://en.wikipedia.org/wiki/CHIP-8)

## Auteur

Aetis404

Développé dans le cadre d'un projet d'apprentissage du language C et de l'émulation de systèmes.
