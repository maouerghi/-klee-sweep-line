# KLEE SWEEP-LINE - GUIDE PROFESSIONNEL

**Guide complet pour compiler, exécuter et utiliser le projet**

---

##  TABLE DES MATIÈRES

1. [Présentation du projet](#présentation)
2. [Installation rapide](#installation)
3. [Compilation](#compilation)
4. [Exécution](#exécution)
5. [Tests](#tests)
6. [Visualisation](#visualisation)
7. [Structure du projet](#structure)
8. [Référence des commandes](#référence)
10. [Workflows recommandés](#workflows)

---

##  PRÉSENTATION DU PROJET {#présentation}

### Objectif

Résoudre le **problème de mesure de Klee** : calculer l'aire totale couverte par l'union de n rectangles alignés sur les axes.

```
Entrée: n rectangles          Sortie: Aire de l'union
┌────┐
│ R1 │   ┌──────┐
└────┘   │  R2  │             Aire = 175
    ┌────┴──┐   │
    │  R3   └───┘
    └───────┘
```

### Algorithme

**Technique** : Ligne de balayage + Arbre de segments  
**Complexité** : O(n log n) - optimal  
**Langage** : C++17

### Modules

```
Module 0: Géométrie          (Rectangle, Point)
Module 1: Événements         (START/END)
Module 2: Compression        (Coordonnées → indices)
Module 3: Arbre de segments  (Maintien couverture)
Module 4: Algorithme complet (Sweep line)
Module 5: Visualisation      (Python)
```

---

##  INSTALLATION RAPIDE {#installation}

### Prérequis

```bash
# Vérifier les dépendances
make deps
```

**Requis :**
- g++ ≥ 7.0 (support C++17)
- make
- Python3 ≥ 3.7 (pour visualisation)
- matplotlib + numpy (pour visualisation)

### Installation (Linux/Ubuntu)

```bash
# Outils C++
sudo apt-get update
sudo apt-get install build-essential g++ make

# Python
sudo apt-get install python3 python3-pip

# Bibliothèques Python
pip3 install matplotlib numpy
```


### Vérification

```bash
# Tout vérifier en une commande
make deps

# Devrait afficher:
# g++ (C++17):    ✓ installé
# make:           ✓ installé
# Python3:        ✓ installé
# matplotlib:     ✓ installé
# numpy:          ✓ installé
```

---

##  COMPILATION {#compilation}

### Compilation standard

```bash
# Compiler tout (programme + tests)
make all
```

**Sortie attendue :**
```
 Compilation du programme principal...
 Programme principal compilé : src/main

 Compilation du test runner...
 test_runner compilé



Programme principal : src/main
Test runner         : test_runner

Pour exécuter:
  ./src/main examples/simple.txt
  make test
  make help
```

### Compilation sélective

```bash
# Programme principal uniquement
make main

# Tests uniquement
make tests

# Test runner uniquement
make test_runner
```

### Compilation en mode debug

```bash
# Avec symboles debug + pas d'optimisation
make debug

# Puis utiliser avec gdb
gdb ./src/main
(gdb) run examples/simple.txt
(gdb) backtrace
```

### Nettoyage

```bash
# Nettoyer les fichiers compilés
make clean

# Nettoyer tout (y compris résultats JSON)
make cleanall
```

### Recompilation complète

```bash
# Nettoyer puis recompiler
make clean && make all
```

---

##  EXÉCUTION {#exécution}

### Méthode 1 : Directe

```bash
./src/main examples/simple.txt
```

### Méthode 2 : Via Makefile

```bash
make run FILE=examples/simple.txt
```

### Méthode 3 : Mode interactif

```bash
make interactive
```

**Menu interactif :**
```
         KLEE'S MEASURE PROBLEM SOLVER              
        Interactive Mode                           

Main Menu:
  1. Enter rectangles manually
  2. Load from file
  3. Run example test
  4. Run all examples
  5. Show algorithm trace
  6. Help / About
  0. Exit

Your choice:
```

### Sortie du programme

**Exemple avec `simple.txt` (2 rectangles) :**

```

 KLEE'S MEASURE PROBLEM SOLVER                    

Reading file: examples/simple.txt

Rectangles:
  [1] (0, 0) to (10, 10)
  [2] (5, 5) to (15, 15)

Computing area...
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

✓ Total area: 175

Details:
  • Number of rectangles: 2
  • Events generated: 4
  • Unique Y-coordinates: 4
  • Computation time: 0.12 ms

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
```

### Exemples disponibles

| Fichier | Description | Rectangles | Aire attendue |
|---------|-------------|------------|---------------|
| `simple.txt` | Deux rectangles qui se chevauchent | 2 | 175 |
| `complex.txt` | Configuration complexe | 8 | 358 |
| `overlapping.txt` | Multiples chevauchements | 5 | 370 |
| `grid.txt` | Grille 5×5 | 25 | 2500 |
| `diagonal.txt` | Disposition diagonale | 10 | 1900 |
| `stress.txt` | Test de performance | 41 | 25600 |

### Exécuter tous les exemples

```bash
make batch
```

---

##  TESTS {#tests}

### Exécuter tous les tests

```bash
make test
```

**Sortie détaillée :**
```

  EXÉCUTION DE TOUS LES TESTS                      


━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
  Module 0 : Géométrie
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

Running Module 0 tests (Geometry)...

[Test 1/10] Rectangle creation           ✓ PASS
[Test 2/10] Rectangle validation         ✓ PASS
[Test 3/10] Area calculation             ✓ PASS
[Test 4/10] Overlap detection            ✓ PASS
[Test 5/10] Point containment            ✓ PASS
[Test 6/10] Edge cases                   ✓ PASS
[Test 7/10] Negative coordinates         ✓ PASS
[Test 8/10] Zero-area rectangles         ✓ PASS
[Test 9/10] Large coordinates            ✓ PASS
[Test 10/10] Rectangle equality          ✓ PASS

Result: 10/10 tests passed

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
  Module 1 : Événements
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

[... tests pour modules 1, 2, 3, 4 ...]


```

### Tests par module

```bash
# Module 0 : Géométrie
./tests/test_geometry

# Module 1 : Événements
./tests/test_event

# Module 2 : Compression
./tests/test_compressor

# Module 3 : Arbre de segments
./tests/test_segment_tree

# Module 4 : Intégration
./tests/test_complete
```

### Test runner

```bash
# Compiler et exécuter
make run_test_runner

# Ou directement
./test_runner
```

---

##  VISUALISATION {#visualisation}

### Mode normal (vue statique)

```bash
make visualize FILE=results/simple.json
```

### Mode interactif (avec contrôles)

```bash
# Méthode 1 : Raccourci
make viz_interactive FILE=results/simple.json

# Méthode 2 : Flag INTERACTIVE
make visualize FILE=results/simple.json INTERACTIVE=1

# Méthode 3 : Direct Python
python3 viz_from_json.py results/simple.json --interactive
```

### Interface interactive

```
┌─────────────────────────────────────────────────────┐
│  KLEE SWEEP-LINE VISUALIZATION                      │
├─────────────────────────────────────────────────────┤
│  ┌───────────────┐  ┌──────────────────┐          │
│  │  RECTANGLES   │  │  INFORMATIONS    │          │
│  │  [2D Plot]    │  │  Étape: 3/8      │          │
│  │               │  │  Position X: 5   │          │
│  │  🔴 Ligne     │  │  Hauteur: 15     │          │
│  │     rouge     │  │  Aire cumul: 50  │          │
│  └───────────────┘  └──────────────────┘          │
│                                                     │
│  [◀ Prev] [▶ Play] [▶▶ Next] [⟲ Reset]            │
│  [================== Slider ==================]    │
└─────────────────────────────────────────────────────┘
```

**Contrôles :**
- **◀ Previous** : Étape précédente
- **▶ Play/Pause** : Animation automatique
- **▶▶ Next** : Étape suivante
- **⟲ Reset** : Retour au début
- **Slider** : Navigation directe

### Workflow complet avec visualisation

```bash
# 1. Compiler
make all

# 2. Exécuter (génère JSON automatiquement)
./src/main examples/simple.txt

# 3. Vérifier que JSON existe
ls -l results/.simple.json

# 4. Visualiser en mode interactif
make viz_interactive FILE=results/simple.json
```

### Visualiser tous les résultats

```bash
make visualize_all
```

---

##  STRUCTURE DU PROJET {#structure}

### Arborescence

```
klee-sweep-line/
│
├── Makefile                  # Build automatisé
├── .gitignore                # Fichiers à ignorer
├── README.md                 # Documentation
│
├── include/                  # Headers C++ (5 modules)
│   ├── geometry.hpp          # Module 0: Rectangle, Point
│   ├── event.hpp             # Module 1: Event, EventGenerator
│   ├── compressor.hpp        # Module 2: CoordinateCompression
│   ├── segment_tree.hpp      # Module 3: SegmentTree
│   ├── sweep_algorithm.hpp   # Module 4: KleeSolver
│   ├── visualizer.py         # Visualiseur Python
│   ├── interactive_viz.py    # Visualisation interactive
│   └── __pycache__/          # Cache Python (ignoré)
│
├── src/                      # Sources C++
│   ├── main.cpp              # Programme principal
│   └── main                  # Exécutable (généré)
│
├── tests/                    # Tests unitaires
│   ├── test_geometry.cpp     # Tests Module 0
│   ├── test_event.cpp        # Tests Module 1
│   ├── test_compressor.cpp   # Tests Module 2
│   ├── test_segment_tree.cpp # Tests Module 3
│   ├── test_complete.cpp     # Tests intégration
│   └── test_*                # Exécutables (générés)
│
├── test_runner.cpp           # Runner tous les tests
├── test_runner               # Exécutable (généré)
│
├── examples/                 # Fichiers de test
│   ├── simple.txt            # 2 rectangles → 175
│   ├── complex.txt           # 8 rectangles → 358
│   ├── overlapping.txt       # 5 rectangles → 370
│   ├── grid.txt              # 25 rectangles → 2500
│   ├── diagonal.txt          # 10 rectangles → 1900
│   └── stress.txt            # 41 rectangles → 25600
│
├── results/                  # Résultats JSON (générés)
│   ├── simple.json
│   ├── complex.json
│   └── ...
│
├── docs/                     # Documentation
│   ├── ALGORITHM.md
│   ├── MODULE_0.md
│   ├── MODULE_1.md
│   └── ...
│
├── run_all_tests.sh          # Script batch tests
└── viz_from_json.py          # Visualisation depuis JSON
```

### Format des fichiers d'entrée

```
<nombre de rectangles>
<x1> <y1> <x2> <y2>
<x1> <y1> <x2> <y2>
...
```

**Exemple (`simple.txt`) :**
```
2
0 0 10 10
5 5 15 15
```

### Format des fichiers JSON (sortie)

```json
{
  "rectangles": [
    {"x1": 0, "y1": 0, "x2": 10, "y2": 10},
    {"x1": 5, "y1": 5, "x2": 15, "y2": 15}
  ],
  "events": [ ... ],
  "sweep_steps": [
    {
      "x": 0,
      "height": 10,
      "area": 0,
      "active_intervals": [[0, 10]]
    },
    ...
  ],
  "total_area": 175
}
```

---

##  RÉFÉRENCE DES COMMANDES {#référence}

### Compilation

| Commande | Description |
|----------|-------------|
| `make all` | Compile tout (programme + tests) |
| `make main` | Compile le programme principal |
| `make tests` | Compile tous les tests |
| `make test_runner` | Compile le test runner |
| `make debug` | Compile en mode debug |
| `make clean` | Nettoie les fichiers compilés |
| `make cleanall` | Nettoie tout (y compris JSON) |

### Exécution

| Commande | Description |
|----------|-------------|
| `make run FILE=<file>` | Exécute sur un fichier |
| `make interactive` | Lance le mode interactif |
| `make batch` | Exécute sur tous les exemples |
| `./src/main <file>` | Exécution directe |

### Tests

| Commande | Description |
|----------|-------------|
| `make test` | Compile et exécute tous les tests |
| `make run_test_runner` | Exécute le test runner |
| `./tests/test_geometry` | Test Module 0 |
| `./tests/test_event` | Test Module 1 |
| `./tests/test_compressor` | Test Module 2 |
| `./tests/test_segment_tree` | Test Module 3 |
| `./tests/test_complete` | Test Module 4 |

### Visualisation

| Commande | Description |
|----------|-------------|
| `make visualize FILE=<json>` | Visualisation normale |
| `make viz_interactive FILE=<json>` | Visualisation interactive |
| `make visualize FILE=<json> INTERACTIVE=1` | Alternative interactif |
| `make visualize_all` | Visualiser tous les JSON |

### Utilitaires

| Commande | Description |
|----------|-------------|
| `make help` | Affiche l'aide complète |
| `make check` | Vérifie la structure |
| `make deps` | Vérifie les dépendances |
| `make stats` | Affiche les statistiques |
| `make info` | Informations projet |
| `make install_python` | Installe dépendances Python |

---
