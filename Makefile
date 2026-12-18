# --- Compilateur et options ---------------------------------
CXX      := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
CPPFLAGS := -Iinclude -MMD -MP

# --- Dossiers et fichiers -----------------------------------
SRC_DIR   := src
TEST_DIR  := tests
BUILD_DIR := build
EXEC      := $(BUILD_DIR)/seirdv
EXEC_TEST := $(BUILD_DIR)/tests

# Sources du programme
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

# Sources des tests : tout src/ SAUF main.cpp, plus tout tests/
OBJS_SANS_MAIN := $(filter-out $(BUILD_DIR)/main.o,$(OBJS))
TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJS := $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/test_objs/%.o,$(TEST_SRCS))

DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

# --- Cibles principales -------------------------------------
.PHONY: all run test clean

all: $(EXEC)

# Programme principal
$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Exécutable de tests
$(EXEC_TEST): $(OBJS_SANS_MAIN) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Compilation des sources : src/X.cpp -> build/X.o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# Compilation des tests : tests/X.cpp -> build/test_objs/X.o
$(BUILD_DIR)/test_objs/%.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)/test_objs
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -I$(TEST_DIR) -c $< -o $@

# Création des dossiers si besoin
$(BUILD_DIR) $(BUILD_DIR)/test_objs:
	mkdir -p $@

# Compile puis lance le programme
run: $(EXEC)
	./$(EXEC) $(ARGS)

# Compile puis lance les tests
test: $(EXEC_TEST)
	./$(EXEC_TEST)

# Supprime tout ce qui a été généré
clean:
	rm -rf $(BUILD_DIR)

# --- Dépendances automatiques aux .h ------------------------
-include $(DEPS)
