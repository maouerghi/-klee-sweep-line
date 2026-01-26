#!/bin/bash

# ============================================================================
# KLEE SWEEP-LINE - QUICK START
# ============================================================================
# Script de test rapide pour vérifier que tout fonctionne

# Couleurs
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}╔════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║  KLEE SWEEP-LINE - DÉMARRAGE RAPIDE               ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════════════╝${NC}"
echo ""

# ============================================================================
# ÉTAPE 1 : VÉRIFIER LA STRUCTURE
# ============================================================================
echo -e "${YELLOW}📁 Vérification de la structure...${NC}"

if [ ! -f "Makefile" ]; then
    echo -e "${RED}❌ Makefile manquant${NC}"
    echo "Copiez le Makefile dans le répertoire du projet"
    exit 1
fi

if [ ! -d "include" ]; then
    echo -e "${RED}❌ Répertoire include/ manquant${NC}"
    exit 1
fi

if [ ! -d "src" ]; then
    echo -e "${RED}❌ Répertoire src/ manquant${NC}"
    exit 1
fi

if [ ! -d "tests" ]; then
    echo -e "${RED}❌ Répertoire tests/ manquant${NC}"
    exit 1
fi

if [ ! -d "examples" ]; then
    echo -e "${RED}❌ Répertoire examples/ manquant${NC}"
    exit 1
fi

echo -e "${GREEN}✓ Structure OK${NC}"
echo ""

# ============================================================================
# ÉTAPE 2 : VÉRIFIER LES DÉPENDANCES
# ============================================================================
echo -e "${YELLOW}🔍 Vérification des dépendances...${NC}"

# Vérifier g++
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}❌ g++ non installé${NC}"
    echo "Installation: sudo apt-get install g++"
    exit 1
fi
echo -e "${GREEN}✓ g++ installé${NC}"

# Vérifier make
if ! command -v make &> /dev/null; then
    echo -e "${RED}❌ make non installé${NC}"
    echo "Installation: sudo apt-get install make"
    exit 1
fi
echo -e "${GREEN}✓ make installé${NC}"

# Vérifier Python3
if ! command -v python3 &> /dev/null; then
    echo -e "${YELLOW}⚠️  Python3 non installé (optionnel pour visualisation)${NC}"
else
    echo -e "${GREEN}✓ Python3 installé${NC}"
    
    # Vérifier matplotlib
    if python3 -c "import matplotlib" 2>/dev/null; then
        echo -e "${GREEN}✓ matplotlib installé${NC}"
    else
        echo -e "${YELLOW}⚠️  matplotlib manquant (optionnel)${NC}"
        echo "Installation: pip3 install matplotlib numpy"
    fi
fi

echo ""

# ============================================================================
# ÉTAPE 3 : NETTOYER ET COMPILER
# ============================================================================
echo -e "${YELLOW}🔨 Compilation du projet...${NC}"

# Nettoyer d'abord
make clean > /dev/null 2>&1

# Compiler
make all

if [ $? -ne 0 ]; then
    echo -e "${RED}❌ Erreur de compilation${NC}"
    echo ""
    echo "Erreurs possibles:"
    echo "  1. Version de g++ trop ancienne (besoin >= 7.0)"
    echo "  2. Fichiers sources manquants"
    echo "  3. Erreurs dans le code"
    echo ""
    echo "Vérifiez avec: g++ --version"
    exit 1
fi

echo ""

# ============================================================================
# ÉTAPE 4 : VÉRIFIER LES EXÉCUTABLES
# ============================================================================
echo -e "${YELLOW}🔍 Vérification des exécutables...${NC}"

if [ ! -f "src/main" ]; then
    echo -e "${RED}❌ src/main non créé${NC}"
    exit 1
fi
echo -e "${GREEN}✓ src/main créé${NC}"

if [ ! -f "test_runner" ]; then
    echo -e "${YELLOW}⚠️  test_runner non créé${NC}"
else
    echo -e "${GREEN}✓ test_runner créé${NC}"
fi

echo ""

# ============================================================================
# ÉTAPE 5 : TESTER SUR UN EXEMPLE
# ============================================================================
echo -e "${YELLOW}🧪 Test sur exemple simple...${NC}"

if [ ! -f "examples/simple.txt" ]; then
    echo -e "${RED}❌ examples/simple.txt manquant${NC}"
    exit 1
fi

./src/main examples/simple.txt > test_output.txt 2>&1

if grep -q "Total area: 175" test_output.txt; then
    echo -e "${GREEN}✓ Test simple réussi (aire = 175)${NC}"
else
    echo -e "${RED}❌ Test simple échoué${NC}"
    echo "Sortie:"
    cat test_output.txt
    rm test_output.txt
    exit 1
fi

rm test_output.txt
echo ""

# ============================================================================
# ÉTAPE 6 : EXÉCUTER LES TESTS UNITAIRES
# ============================================================================
echo -e "${YELLOW}🧪 Exécution des tests unitaires...${NC}"

# Compiler les tests si pas déjà fait
if [ ! -f "tests/test_geometry" ]; then
    echo "Compilation des tests..."
    make tests > /dev/null 2>&1
fi

# Compter les tests qui passent
PASSED=0
TOTAL=0

if [ -f "tests/test_geometry" ]; then
    ./tests/test_geometry > /dev/null 2>&1 && ((PASSED++))
    ((TOTAL++))
fi

if [ -f "tests/test_event" ]; then
    ./tests/test_event > /dev/null 2>&1 && ((PASSED++))
    ((TOTAL++))
fi

if [ -f "tests/test_compressor" ]; then
    ./tests/test_compressor > /dev/null 2>&1 && ((PASSED++))
    ((TOTAL++))
fi

if [ -f "tests/test_segment_tree" ]; then
    ./tests/test_segment_tree > /dev/null 2>&1 && ((PASSED++))
    ((TOTAL++))
fi

if [ -f "tests/test_complete" ]; then
    ./tests/test_complete > /dev/null 2>&1 && ((PASSED++))
    ((TOTAL++))
fi

if [ $PASSED -eq $TOTAL ]; then
    echo -e "${GREEN}✓ Tous les tests compilés et exécutés ($PASSED/$TOTAL)${NC}"
else
    echo -e "${YELLOW}⚠️  Certains tests n'ont pas passé ($PASSED/$TOTAL)${NC}"
fi

echo ""

# ============================================================================
# RÉSUMÉ
# ============================================================================
echo -e "${GREEN}╔════════════════════════════════════════════════════╗${NC}"
echo -e "${GREEN}║  ✓ DÉMARRAGE RAPIDE TERMINÉ AVEC SUCCÈS !         ║${NC}"
echo -e "${GREEN}╚════════════════════════════════════════════════════╝${NC}"
echo ""
echo -e "${BLUE}Commandes disponibles:${NC}"
echo "  ./src/main examples/simple.txt     - Exécuter sur un exemple"
echo "  make test                          - Exécuter tous les tests"
echo "  make batch                         - Tester tous les exemples"
echo "  make help                          - Aide complète"
echo ""
echo -e "${BLUE}Prochaines étapes:${NC}"
echo "  1. Testez d'autres exemples:"
echo "     ./src/main examples/complex.txt"
echo "     ./src/main examples/grid.txt"
echo ""
echo "  2. Visualisez les résultats:"
echo "     make visualize FILE=results/simple.json"
echo ""
echo "  3. Exécutez tous les tests:"
echo "     make test"
echo ""
echo -e "${GREEN}Projet prêt à l'emploi !${NC} 🎉"
echo ""
