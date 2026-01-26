# ============================================================================
# KLEE SWEEP-LINE - MAKEFILE
# ============================================================================
# Compilation automatisée pour le problème de mesure de Klee
# Structure: headers dans include/, sources dans src/, tests dans tests/

# ============================================================================
# CONFIGURATION
# ============================================================================

# Compilateur et flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O3
DEBUG_FLAGS := -g -DDEBUG
INCLUDE := -Iinclude

# Répertoires
SRC_DIR := src
INCLUDE_DIR := include
TEST_DIR := tests
RESULTS_DIR := results
EXAMPLES_DIR := examples

# Fichiers sources
MAIN_SRC := $(SRC_DIR)/main.cpp
TEST_RUNNER_SRC := test_runner.cpp

# Exécutables
MAIN_EXEC := $(SRC_DIR)/main
TEST_RUNNER_EXEC := test_runner
TEST_COMPLETE_EXEC := $(TEST_DIR)/test_complete
TEST_GEOMETRY_EXEC := $(TEST_DIR)/test_geometry
TEST_EVENT_EXEC := $(TEST_DIR)/test_event
TEST_COMPRESSOR_EXEC := $(TEST_DIR)/test_compressor
TEST_SEGMENT_TREE_EXEC := $(TEST_DIR)/test_segment_tree

# Python scripts
VIZ_FROM_JSON := viz_from_json.py

# Couleurs
GREEN := \033[0;32m
YELLOW := \033[1;33m
RED := \033[0;31m
BLUE := \033[0;34m
NC := \033[0m

# ============================================================================
# CIBLES PRINCIPALES
# ============================================================================

.PHONY: all clean test run visualize help

all: $(MAIN_EXEC) $(TEST_RUNNER_EXEC)
	@echo "$(GREEN)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(GREEN)║  ✓ BUILD COMPLET TERMINÉ                          ║$(NC)"
	@echo "$(GREEN)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "Programme principal : $(MAIN_EXEC)"
	@echo "Test runner         : $(TEST_RUNNER_EXEC)"
	@echo ""
	@echo "Pour exécuter:"
	@echo "  ./$(MAIN_EXEC) $(EXAMPLES_DIR)/simple.txt"
	@echo "  make test"

help:
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  KLEE SWEEP-LINE - AIDE MAKEFILE                  ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)Cibles principales:$(NC)"
	@echo "  make all         - Compile tout (programme + test runner)"
	@echo "  make main        - Compile uniquement le programme principal"
	@echo "  make tests       - Compile tous les tests"
	@echo "  make test        - Compile et exécute tous les tests"
	@echo "  make interactive - Lance le mode interactif 🎮"
	@echo "  make run         - Exécute le programme principal"
	@echo "  make batch       - Exécute les tests batch (tous les exemples)"
	@echo "  make clean       - Nettoie les fichiers compilés"
	@echo "  make cleanall    - Nettoie tout (y compris résultats)"
	@echo ""
	@echo "$(YELLOW)Visualisation:$(NC)"
	@echo "  make visualize FILE=results/simple.json"
	@echo "                   - Visualisation normale"
	@echo "  make visualize FILE=results/simple.json INTERACTIVE=1"
	@echo "                   - Visualisation interactive"
	@echo "  make viz_interactive FILE=results/simple.json"
	@echo "                   - Raccourci pour mode interactif"
	@echo "  make visualize_all"
	@echo "                   - Visualiser tous les résultats"
	@echo ""
	@echo "$(YELLOW)Exemples d'utilisation:$(NC)"
	@echo "  make all"
	@echo "  make interactive              # Menu interactif"
	@echo "  ./src/main examples/simple.txt"
	@echo "  make test"
	@echo "  make viz_interactive FILE=results/simple.json"
	@echo ""
	@echo "$(YELLOW)Utilitaires:$(NC)"
	@echo "  make check       - Vérifie la structure du projet"
	@echo "  make stats       - Affiche les statistiques du code"
	@echo "  make info        - Informations sur le projet"
	@echo "  make deps        - Vérifie les dépendances"

# ============================================================================
# COMPILATION - PROGRAMME PRINCIPAL
# ============================================================================

main: $(MAIN_EXEC)

$(MAIN_EXEC): $(MAIN_SRC)
	@echo "$(YELLOW)🔨 Compilation du programme principal...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ Programme principal compilé : $@$(NC)"

# ============================================================================
# COMPILATION - TESTS
# ============================================================================

tests: $(TEST_RUNNER_EXEC) $(TEST_COMPLETE_EXEC) $(TEST_GEOMETRY_EXEC) \
       $(TEST_EVENT_EXEC) $(TEST_COMPRESSOR_EXEC) $(TEST_SEGMENT_TREE_EXEC)
	@echo "$(GREEN)✓ Tous les tests compilés$(NC)"

$(TEST_RUNNER_EXEC): $(TEST_RUNNER_SRC)
	@echo "$(YELLOW)🔨 Compilation test_runner...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_runner compilé$(NC)"

$(TEST_COMPLETE_EXEC): $(TEST_DIR)/test_complete.cpp
	@echo "$(YELLOW)🔨 Compilation test_complete...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_complete compilé$(NC)"

$(TEST_GEOMETRY_EXEC): $(TEST_DIR)/test_geometry.cpp
	@echo "$(YELLOW)🔨 Compilation test_geometry...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_geometry compilé$(NC)"

$(TEST_EVENT_EXEC): $(TEST_DIR)/test_event.cpp
	@echo "$(YELLOW)🔨 Compilation test_event...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_event compilé$(NC)"

$(TEST_COMPRESSOR_EXEC): $(TEST_DIR)/test_compressor.cpp
	@echo "$(YELLOW)🔨 Compilation test_compressor...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_compressor compilé$(NC)"

$(TEST_SEGMENT_TREE_EXEC): $(TEST_DIR)/test_segment_tree.cpp
	@echo "$(YELLOW)🔨 Compilation test_segment_tree...$(NC)"
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -o $@
	@echo "$(GREEN)✓ test_segment_tree compilé$(NC)"

# ============================================================================
# EXÉCUTION - TESTS
# ============================================================================

test: tests
	@echo ""
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  EXÉCUTION DE TOUS LES TESTS                      ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@echo "$(YELLOW)  Module 0 : Géométrie$(NC)"
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@./$(TEST_GEOMETRY_EXEC) || true
	@echo ""
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@echo "$(YELLOW)  Module 1 : Événements$(NC)"
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@./$(TEST_EVENT_EXEC) || true
	@echo ""
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@echo "$(YELLOW)  Module 2 : Compression$(NC)"
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@./$(TEST_COMPRESSOR_EXEC) || true
	@echo ""
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@echo "$(YELLOW)  Module 3 : Arbre de segments$(NC)"
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@./$(TEST_SEGMENT_TREE_EXEC) || true
	@echo ""
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@echo "$(YELLOW)  Module 4 : Intégration complète$(NC)"
	@echo "$(YELLOW)━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━$(NC)"
	@./$(TEST_COMPLETE_EXEC) || true
	@echo ""
	@echo "$(GREEN)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(GREEN)║  ✓ TOUS LES TESTS EXÉCUTÉS                        ║$(NC)"
	@echo "$(GREEN)╚════════════════════════════════════════════════════╝$(NC)"

# Test runner uniquement (compilation)
test_runner: $(TEST_RUNNER_EXEC)

# Exécuter le test runner
run_test_runner: $(TEST_RUNNER_EXEC)
	@echo "$(YELLOW)🧪 Exécution du test runner...$(NC)"
	./$(TEST_RUNNER_EXEC)

# ============================================================================
# EXÉCUTION - PROGRAMME PRINCIPAL
# ============================================================================

run: $(MAIN_EXEC)
	@echo "$(YELLOW)▶️  Exécution du programme principal...$(NC)"
	@if [ -n "$(FILE)" ]; then \
		./$(MAIN_EXEC) $(FILE); \
	else \
		echo "$(RED)Usage: make run FILE=examples/simple.txt$(NC)"; \
		echo "ou directement: ./$(MAIN_EXEC) examples/simple.txt"; \
	fi

# Mode interactif (lance le menu)
interactive: $(MAIN_EXEC)
	@echo "$(YELLOW)🎮 Lancement du mode interactif...$(NC)"
	@./$(MAIN_EXEC)

# Exécuter sur tous les exemples
batch: $(MAIN_EXEC)
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  TESTS BATCH - TOUS LES EXEMPLES                  ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@chmod +x run_all_tests.sh
	./run_all_tests.sh

# ============================================================================
# VISUALISATION
# ============================================================================

visualize:
	@if [ -z "$(FILE)" ]; then \
		echo "$(RED)Erreur: Spécifier un fichier JSON$(NC)"; \
		echo "Usage: make visualize FILE=results/simple.json"; \
		echo "       make visualize FILE=results/simple.json INTERACTIVE=1"; \
		exit 1; \
	fi
	@echo "$(YELLOW)🎨 Visualisation de $(FILE)...$(NC)"
	@if [ -n "$(INTERACTIVE)" ]; then \
		echo "$(CYAN)Mode interactif activé$(NC)"; \
		python3 $(VIZ_FROM_JSON) $(FILE) --interactive; \
	else \
		python3 $(VIZ_FROM_JSON) $(FILE); \
	fi

# Visualisation interactive (raccourci)
viz_interactive:
	@if [ -z "$(FILE)" ]; then \
		echo "$(RED)Erreur: Spécifier un fichier JSON$(NC)"; \
		echo "Usage: make viz_interactive FILE=results/simple.json"; \
		exit 1; \
	fi
	@echo "$(YELLOW)🎨 Visualisation interactive de $(FILE)...$(NC)"
	python3 $(VIZ_FROM_JSON) $(FILE) --interactive

# Visualisation de tous les résultats (non-interactif)
visualize_all:
	@echo "$(YELLOW)🎨 Génération des visualisations...$(NC)"
	@for json in $(RESULTS_DIR)/*.json; do \
		echo "Visualizing $$json..."; \
		python3 $(VIZ_FROM_JSON) $$json; \
	done

# ============================================================================
# NETTOYAGE
# ============================================================================

clean:
	@echo "$(YELLOW)🧹 Nettoyage des fichiers compilés...$(NC)"
	rm -f $(MAIN_EXEC)
	rm -f $(TEST_RUNNER_EXEC)
	rm -f $(TEST_COMPLETE_EXEC)
	rm -f $(TEST_GEOMETRY_EXEC)
	rm -f $(TEST_EVENT_EXEC)
	rm -f $(TEST_COMPRESSOR_EXEC)
	rm -f $(TEST_SEGMENT_TREE_EXEC)
	rm -f *.o
	rm -rf $(INCLUDE_DIR)/__pycache__
	@echo "$(GREEN)✓ Nettoyage terminé$(NC)"

cleanall: clean
	@echo "$(YELLOW)🧹 Nettoyage complet (y compris résultats)...$(NC)"
	rm -f $(RESULTS_DIR)/*.json
	@echo "$(GREEN)✓ Nettoyage complet terminé$(NC)"

# ============================================================================
# UTILITAIRES
# ============================================================================

check:
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  VÉRIFICATION DE LA STRUCTURE                     ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)Headers (.hpp):$(NC)"
	@ls -1 $(INCLUDE_DIR)/*.hpp 2>/dev/null | sed 's/^/  /' || echo "  $(RED)Aucun trouvé$(NC)"
	@echo ""
	@echo "$(YELLOW)Sources (.cpp):$(NC)"
	@ls -1 $(SRC_DIR)/*.cpp 2>/dev/null | sed 's/^/  /' || echo "  $(RED)Aucune trouvée$(NC)"
	@echo ""
	@echo "$(YELLOW)Tests (.cpp):$(NC)"
	@ls -1 $(TEST_DIR)/*.cpp 2>/dev/null | sed 's/^/  /' || echo "  $(RED)Aucun trouvé$(NC)"
	@echo ""
	@echo "$(YELLOW)Exemples (.txt):$(NC)"
	@ls -1 $(EXAMPLES_DIR)/*.txt 2>/dev/null | sed 's/^/  /' || echo "  $(RED)Aucun trouvé$(NC)"
	@echo ""
	@echo "$(YELLOW)Résultats (.json):$(NC)"
	@ls -1 $(RESULTS_DIR)/*.json 2>/dev/null | sed 's/^/  /' || echo "  $(RED)Aucun trouvé$(NC)"

stats:
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  STATISTIQUES DU PROJET                           ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)Headers (.hpp):$(NC)"
	@find $(INCLUDE_DIR) -name "*.hpp" -exec wc -l {} + 2>/dev/null | tail -1 | awk '{print "  " $$1 " lignes"}' || echo "  0 lignes"
	@echo ""
	@echo "$(YELLOW)Sources + Tests (.cpp):$(NC)"
	@find $(SRC_DIR) $(TEST_DIR) -name "*.cpp" -exec wc -l {} + 2>/dev/null | tail -1 | awk '{print "  " $$1 " lignes"}' || echo "  0 lignes"
	@echo ""
	@echo "$(YELLOW)Python (.py):$(NC)"
	@find . -name "*.py" -not -path "./__pycache__/*" -exec wc -l {} + 2>/dev/null | tail -1 | awk '{print "  " $$1 " lignes"}' || echo "  0 lignes"
	@echo ""
	@echo "$(YELLOW)Documentation (.md):$(NC)"
	@find docs -name "*.md" -exec wc -l {} + 2>/dev/null | tail -1 | awk '{print "  " $$1 " lignes"}' || echo "  0 lignes"

deps:
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  VÉRIFICATION DES DÉPENDANCES                     ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@printf "%-20s" "g++ (C++17):"
	@which $(CXX) > /dev/null && echo "$(GREEN)✓ installé$(NC)" || echo "$(RED)✗ manquant$(NC)"
	@printf "%-20s" "make:"
	@which make > /dev/null && echo "$(GREEN)✓ installé$(NC)" || echo "$(RED)✗ manquant$(NC)"
	@printf "%-20s" "Python3:"
	@which python3 > /dev/null && echo "$(GREEN)✓ installé$(NC)" || echo "$(RED)✗ manquant$(NC)"
	@printf "%-20s" "matplotlib:"
	@python3 -c "import matplotlib" 2>/dev/null && echo "$(GREEN)✓ installé$(NC)" || echo "$(RED)✗ manquant$(NC)"
	@printf "%-20s" "numpy:"
	@python3 -c "import numpy" 2>/dev/null && echo "$(GREEN)✓ installé$(NC)" || echo "$(RED)✗ manquant$(NC)"

install_python:
	@echo "$(YELLOW)📦 Installation des dépendances Python...$(NC)"
	pip3 install matplotlib numpy
	@echo "$(GREEN)✓ Dépendances Python installées$(NC)"

info:
	@echo "$(BLUE)╔════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  KLEE SWEEP-LINE - INFORMATIONS                   ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)Configuration:$(NC)"
	@echo "  Compilateur  : $(CXX)"
	@echo "  Flags        : $(CXXFLAGS)"
	@echo "  Include      : $(INCLUDE)"
	@echo ""
	@echo "$(YELLOW)Structure:$(NC)"
	@echo "  Headers      : $(INCLUDE_DIR)/"
	@echo "  Sources      : $(SRC_DIR)/"
	@echo "  Tests        : $(TEST_DIR)/"
	@echo "  Exemples     : $(EXAMPLES_DIR)/"
	@echo "  Résultats    : $(RESULTS_DIR)/"
	@echo ""
	@echo "$(YELLOW)Exécutables:$(NC)"
	@echo "  Principal    : $(MAIN_EXEC)"
	@echo "  Test runner  : $(TEST_RUNNER_EXEC)"
	@echo ""
	@$(MAKE) -s deps

# ============================================================================
# PHONY TARGETS
# ============================================================================

.PHONY: all main tests test test_runner run run_test_runner batch interactive \
        visualize viz_interactive visualize_all clean cleanall \
        check stats deps install_python info help