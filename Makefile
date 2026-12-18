# Compilateur et options
CXX      := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
CPPFLAGS := -Iinclude -MMD -MP

# Dossiers et fichiers
SRC_DIR   := src
BUILD_DIR := build
EXEC      := $(BUILD_DIR)/seirdv

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# Cibles principales
.PHONY: all run clean

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(EXEC)
	./$(EXEC) $(ARGS)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)