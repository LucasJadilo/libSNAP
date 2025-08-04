################################################################################
# @file   makefile
# @author Lucas Jadilo (template), Gemini (modifications)
# @brief  Build automation for multi-target projects using GNU Make.
################################################################################

# --- Configuration ---

# Targets to build. Corresponds to the numbered configurations below.
ENABLE_TARGETS := 1 2 3 4 5 6 7 8

# Include directories
INC_DIRS := src test/unity

# Build and Documentation directories
BUILD_DIR := build
BIN_DIR   := $(BUILD_DIR)/bin
OBJ_DIR   := $(BUILD_DIR)/obj
DOC_DIR   := doc/doxygen
HTML_DIR  := $(DOC_DIR)/html
DOXYFILE  := $(DOC_DIR)/doxyfile

# Compilers
CC  := gcc
CXX := g++

# --- Target Definitions ---

# 1: Test executable
1_TARGET    := test
1_SRC_FILES := src/snap.c test/test_snap.c test/unity/unity.c test/unity/unity_fixture.c

# 2: C Example 1
2_TARGET    := example1
2_SRC_FILES := src/snap.c src/examples/example1.c

# 3: C Example 2
3_TARGET    := example2
3_SRC_FILES := src/snap.c src/examples/example2.c

# 4: C Example 3
4_TARGET    := example3
4_SRC_FILES := src/snap.c src/examples/example3.c

# 5: C Example 4
5_TARGET    := example4
5_SRC_FILES := src/snap.c src/examples/example4.c

# 6: Original C++ Example
6_TARGET    := example_cpp
6_SRC_FILES := src/snap.c src/libSnap.cpp src/examples/example_cpp.cpp

# 7: SnapBuilder C++ Example
7_TARGET    := example_builder
7_SRC_FILES := src/snap.c src/libSnap.cpp src/SnapBuilder.cpp src/examples/example_builder.cpp

# 8: PacketFinder C++ Example
8_TARGET    := example_finder
8_SRC_FILES := src/snap.c src/libSnap.cpp src/PacketFinder.cpp src/examples/example_finder.cpp


# --- Compiler and Linker Flags ---

# Common preprocessor flags
CPPFLAGS  = $(addprefix -I ,$(INC_DIRS))
CPPFLAGS += -MMD -MP -MF $(patsubst $(OBJ_DIR)/%.o,$(OBJ_DIR)/%.d,$@) -MT $@
CPPFLAGS += -D UNITY_FIXTURE_NO_EXTRAS
CPPFLAGS += -D SNAP_SIZE_USER_HASH=3
CPPFLAGS += -D SNAP_CRC8_TABLE
CPPFLAGS += -D SNAP_CRC16_TABLE
CPPFLAGS += -D SNAP_CRC32_TABLE

# C compiler flags (from old makefile for stricter checking)
CFLAGS := -c -std=c99 -O2 -fdata-sections -ffunction-sections -Werror
CFLAGS += -Wall -Wextra -Wpedantic -Wcast-align -Wpointer-arith -Wswitch-default
CFLAGS += -Wshadow -Wdouble-promotion -Wformat=2 -Wformat-truncation -Wconversion
CFLAGS += -Wundef -Wunused-macros -Wunreachable-code -Wno-unknown-pragmas
CFLAGS += -Wold-style-definition -Wstrict-prototypes -Werror=implicit-function-declaration

# C++ compiler flags
CXXFLAGS := -c -std=c++20 -O2 -fdata-sections -ffunction-sections -Wall -Wextra -Wpedantic -Werror

# Linker flags
LDFLAGS := -Wl,--gc-sections

# --- File Definitions ---

# Set target extension based on OS
ifeq ($(OS),Windows_NT)
    TARGET_EXTENSION := .exe
    OPENDOC := cd $(HTML_DIR) & start index.html
    CLEANDOC := del /q $(subst /,\,$(DOC_DIR)/*.chm) 1>nul 2>nul & rmdir /s /q $(subst /,\,$(HTML_DIR)) 1>nul 2>nul || rem
else
    TARGET_EXTENSION :=
    OPENDOC := firefox ${PWD}/$(HTML_DIR)/index.html
    CLEANDOC := rm -rf $(HTML_DIR) $(DOC_DIR)/*.chm
endif

# Generate object file paths for each target
1_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(1_SRC_FILES)))
2_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(2_SRC_FILES)))
3_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(3_SRC_FILES)))
4_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(4_SRC_FILES)))
5_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(5_SRC_FILES)))
6_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(6_SRC_FILES))) \
          $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(filter %.cpp,$(6_SRC_FILES)))
7_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(7_SRC_FILES))) \
          $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(filter %.cpp,$(7_SRC_FILES)))
8_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(filter %.c,$(8_SRC_FILES))) \
          $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(filter %.cpp,$(8_SRC_FILES)))

# Generate dependency file paths
ALL_OBJS  := $(1_OBJS) $(2_OBJS) $(3_OBJS) $(4_OBJS) $(5_OBJS) $(6_OBJS) $(7_OBJS) $(8_OBJS)
DEP_FILES := $(ALL_OBJS:.o=.d)

# --- Main Targets ---

.PHONY: all
all: $(foreach target,$(ENABLE_TARGETS),$(BIN_DIR)/$($(target)_TARGET)$(TARGET_EXTENSION))

# --- Run Targets ---
.PHONY: run_test run_example1 run_example2 run_example3 run_example4 run_example_cpp run_builder run_finder

run_test: $(BIN_DIR)/$(1_TARGET)$(TARGET_EXTENSION)
	@./$^

run_example1: $(BIN_DIR)/$(2_TARGET)$(TARGET_EXTENSION)
	@./$^

run_example2: $(BIN_DIR)/$(3_TARGET)$(TARGET_EXTENSION)
	@./$^

run_example3: $(BIN_DIR)/$(4_TARGET)$(TARGET_EXTENSION)
	@./$^

run_example4: $(BIN_DIR)/$(5_TARGET)$(TARGET_EXTENSION)
	@./$^

run_example_cpp: $(BIN_DIR)/$(6_TARGET)$(TARGET_EXTENSION)
	@./$^

run_builder: $(BIN_DIR)/$(7_TARGET)$(TARGET_EXTENSION)
	@./$^

run_finder: $(BIN_DIR)/$(8_TARGET)$(TARGET_EXTENSION)
	@./$^

# --- Compilation Rules ---

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $<

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $<

# --- Linking Rules (Explicit) ---

$(BIN_DIR)/$(1_TARGET)$(TARGET_EXTENSION): $(1_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(2_TARGET)$(TARGET_EXTENSION): $(2_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(3_TARGET)$(TARGET_EXTENSION): $(3_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(4_TARGET)$(TARGET_EXTENSION): $(4_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(5_TARGET)$(TARGET_EXTENSION): $(5_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(6_TARGET)$(TARGET_EXTENSION): $(6_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(7_TARGET)$(TARGET_EXTENSION): $(7_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/$(8_TARGET)$(TARGET_EXTENSION): $(8_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^


# --- Housekeeping & Documentation ---

-include $(DEP_FILES)

.PHONY: clean
clean:
	@echo "Cleaning build directory..."
	@rm -rf $(BUILD_DIR)

.PHONY: run-format-all
run-format-all:
	@echo "Formatting all C/C++ source and header files..."
	@find src/ test/ -type f \( -name "*.cpp" -o -name "*.c" -o -name "*.hpp" -o -name "*.h" \) -print0 | xargs -0 clang-format -i

.PHONY: doc
doc:
	@echo "Generating Doxygen documentation..."
	@# Create a temporary, corrected Doxyfile to work around environment issues.
	@# This will fix paths, disable problematic options, and check for Graphviz.
	@# 1. Correct INPUT path from ../src to src
	@# 2. Disable HTML Help generation
	@# 3. Clear any hardcoded DOT_PATH (often wrong on different OS)
	@sed -e 's|^INCLUDE_PATH\s*=\s*../src|INCLUDE_PATH = src|' \
	    -e 's|^GENERATE_HTMLHELP\s*=\s*YES|GENERATE_HTMLHELP = NO|' \
	    -e 's|^DOT_PATH\s*=.*|DOT_PATH =|' \
	    $(DOXYFILE) > $(DOXYFILE).tmp

	@# 4. Conditionally disable DOT graph generation if 'dot' command is not found
	@if ! hash dot 2>/dev/null; then \
		echo "Warning: 'dot' (from Graphviz) not found. Disabling call graphs."; \
		echo "HAVE_DOT = NO" >> $(DOXYFILE).tmp; \
	fi

	@# Run doxygen with the temporary config and then clean up
	@doxygen $(DOXYFILE).tmp
	@rm -f $(DOXYFILE).tmp

.PHONY: open-doc
open-doc: doc
	@echo "Opening documentation in browser..."
	@$(OPENDOC)

.PHONY: clean-doc
clean-doc:
	@echo "Cleaning documentation files..."
	@$(CLEANDOC)

