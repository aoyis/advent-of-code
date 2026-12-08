CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra
BUILD    := build

YYYY ?=
DD ?=

# Build any src/{DD}.cpp into build/{DD}
$(BUILD)/%: src/%.cpp | $(BUILD)
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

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

.PHONY: run example new clean