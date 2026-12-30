CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
DEPFLAGS := -MMD -MP
BUILD    := build
TARGET   := $(BUILD)/gym

# main.cpp netiek iekļauts testos, tāpēc objektu faili ir sadalīti divās grupās.
LIB_SRC  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJ  := $(patsubst src/%.cpp,$(BUILD)/%.o,$(LIB_SRC))
MAIN_OBJ := $(BUILD)/main.o
TEST_SRC := $(wildcard tests/*.cpp)
TEST_BIN := $(BUILD)/run_tests

.PHONY: all run test clean rebuild help lint

all: $(TARGET)

$(TARGET): $(LIB_OBJ) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

# Automātiski ģenerētās atkarības no galvenes failiem.
-include $(LIB_OBJ:.o=.d) $(MAIN_OBJ:.o=.d)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRC) $(LIB_OBJ) $(wildcard include/*.h) | $(BUILD)
	$(CXX) $(CXXFLAGS) -Itests -o $@ $(TEST_SRC) $(LIB_OBJ)

clean:
	rm -rf $(BUILD)
	rm -f tests/data/*.txt

# Tīrīšana jāpabeidz pirms atkārtotas kompilēšanas.
rebuild:
	$(MAKE) clean
	$(MAKE) all

lint:
	clang-tidy $(wildcard src/*.cpp) $(wildcard tests/*.cpp) -- -std=c++17 -Iinclude

help:
	@echo "Pieejamās komandas:"
	@echo "  make          - uzbūvē programmu (build/gym)"
	@echo "  make run      - uzbūvē un palaiž programmu"
	@echo "  make test     - uzbūvē un palaiž vienībtestus"
	@echo "  make clean    - izdzēš build mapi un testu pagaidu failus"
	@echo "  make rebuild  - notīra un uzbūvē programmu no jauna"
	@echo "  make lint     - pārbauda kodu ar clang-tidy"
	@echo "  make help     - parāda šo sarakstu"
