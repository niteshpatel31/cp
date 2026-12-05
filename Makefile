CXX      := g++
CXXFLAGS := -std=c++23 -g -Wall -Werror -Wextra -fsanitize=address,undefined
LDFLAGS  := -lfmt

file     ?= file
SRC      := $(file).cpp
TARGET   := main 
DEPS     := $(wildcard *.hpp *.h)

.PHONY: run clean FORCE

run: $(TARGET)
	@./$(TARGET) < input > output && bat output -n -f

$(TARGET): $(SRC) $(DEPS) FORCE
	@if [ "$$(cat .last_src 2>/dev/null)" != "$(SRC)" ] || [ "$(SRC)" -nt "$(TARGET)" ] || [ ! -f "$(TARGET)" ]; then \
		$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS) && echo "$(SRC)" > .last_src; \
	fi

FORCE:

clean:
	@rm -rf *.o $(TARGET) output .last_src
