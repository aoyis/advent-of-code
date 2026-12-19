CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -I.
BUILD    := build

YYYY ?=
DD ?=

UTILS_HPP := $(wildcard utils/*.hpp)
UTILS_OBJ := $(patsubst %.cpp,$(BUILD)/%.o,$(wildcard utils/*.cpp))

# Build any src/{DD}.cpp into build/{DD}
$(BUILD)/%: src/%.cpp $(UTILS_OBJ) $(UTILS_HPP)
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< $(UTILS_OBJ) -o $@

# Compile each utils/*.cpp once into build/utils/*.o
$(UTILS_OBJ): $(BUILD)/%.o: %.cpp $(UTILS_HPP)
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

# make run YYYY=? DD=?
run: $(BUILD)/$(YYYY)/$(DD)
	./$< < inputs/$(YYYY)/$(DD).txt

# make run_ex YYYY=? DD=?
run_ex: $(BUILD)/$(YYYY)/$(DD)
	./$< < inputs/$(YYYY)/$(DD)_example.txt

# make new YYYY=? DD=? (scaffold from the template)
new:
	mkdir -p src/$(YYYY) && mkdir -p inputs/$(YYYY)
	cp -n template.cpp src/$(YYYY)/$(DD).cpp
	touch inputs/$(YYYY)/$(DD).txt inputs/$(YYYY)/$(DD)_example.txt

clean:
	rm -rf $(BUILD)

.PHONY: run run_ex new clean