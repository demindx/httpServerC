CC := clang

SRC_DIR := src
INCLUDE_DIR := include
BUILD_DIR := build
TARGET := $(BUILD_DIR)/httpServer

CPPFLAGS := -I$(INCLUDE_DIR)
CFLAGS := -std=c23 -Wall -Wextra -Wpedantic -g -pthread
LDFLAGS :=
LDLIBS := -pthread -lm

# Recursively find every C source, including future module subdirectories.
SOURCES := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)

.PHONY: all run watch dev valgrind clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

-include $(DEPFILES)

run: $(TARGET)
	./$(TARGET)

# Rebuild on C/header edits. -d also notices files added to watched directories.
watch:
	@command -v entr >/dev/null || { echo "entr is required (for example: sudo apt install entr)"; exit 1; }
	@{ printf '%s\n' Makefile; find $(SRC_DIR) $(INCLUDE_DIR) -type f \( -name '*.c' -o -name '*.h' \); } | entr -d -c $(MAKE) all

# Rebuild and restart the running server after a source/header change.
dev:
	@command -v entr >/dev/null || { echo "entr is required (for example: sudo apt install entr)"; exit 1; }
	@{ printf '%s\n' Makefile; find $(SRC_DIR) $(INCLUDE_DIR) -type f \( -name '*.c' -o -name '*.h' \); } | entr -d -c -r $(MAKE) run

valgrind: $(TARGET)
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=valgrind-out.txt ./$(TARGET)

clean:
	$(RM) -r $(BUILD_DIR) valgrind-out.txt
