CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wconversion -DLOCAL -g -O2 -fsanitize=address,undefined
LDFLAGS  := -lfmt

# This Makefile lives in the CP root, next to input / expected / output.
# Neovim calls it as:  make -C <root> run file=/abs/path/to/solution.cpp
file     := test.cpp
TARGET   := main
DEPS     := $(wildcard *.hpp *.h) $(wildcard $(dir $(file))*.hpp $(dir $(file))*.h)

# bat is called batcat on Debian/Ubuntu; fall back to cat if neither exists
BAT      := $(shell command -v bat || command -v batcat)
VIEW      = $(if $(BAT),$(BAT) -n -f --paging=never output,cat -n output)

.PHONY: run check clean distclean FORCE

# run on ./input, show ./output
run: $(TARGET)
	@./$(TARGET) < input > output; rc=$$?; $(VIEW); \
	[ $$rc -eq 0 ] || echo "exit code: $$rc"

# run on ./input, diff against ./expected
check: $(TARGET)
	@[ -f expected ] || { echo "no 'expected' file (run cpfetch.sh <url> first)"; exit 1; }
	@./$(TARGET) < input > output; rc=$$?; \
	[ $$rc -eq 0 ] || echo "exit code: $$rc"; \
	if diff -u -Z --strip-trailing-cr --color=always expected output; then echo "OK"; else echo "FAIL"; fi

$(TARGET): $(file) $(DEPS) FORCE
	@if [ "$$(cat .last_src 2>/dev/null)" != "$(file)" ] || [ ! -f "$(TARGET)" ] \
	  || [ -n "$$(find "$(file)" $(DEPS) -newer "$(TARGET)" 2>/dev/null)" ]; then \
		$(CXX) $(CXXFLAGS) "$(file)" -o $(TARGET) $(LDFLAGS) && echo "$(file)" > .last_src; \
	fi

FORCE:

clean:
	@rm -rf *.o $(TARGET) output .last_src

# also removes fetched samples
distclean: clean
	@rm -f input expected input[0-9]* output[0-9]*
