CC = g++
CFLAGS = -c -Wall -D _DEBUG -ggdb3 -std=c++17 -O0 -Wall -Wextra -Weffc++ -Wc++14-compat -Wmissing-declarations -Wcast-align -Wcast-qual\
-Wchar-subscripts -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-nonliteral -Wformat-security -Wformat=2 -Winline\
-Wnon-virtual-dtor -Woverloaded-virtual -Wpacked -Wpointer-arith -Winit-self -Wredundant-decls -Wshadow -Wsign-conversion -Wsign-promo\
-Wstrict-overflow=2 -Wsuggest-override -Wundef -Wunreachable-code -Wunused -Wvariadic-macros\
-Wno-missing-field-initializers -Wno-narrowing -Wno-old-style-cast -Wno-varargs -Wsuggest-override\
-Wlong-long -fopenmp -fcheck-new -fsized-deallocation -fstack-protector -fstrict-overflow -fno-omit-frame-pointer\
-Wlarger-than=8192 -fPIE -Werror=vla -MP -MMD
LDFLAGS =
BUILD_DIR = build
DUMPS_DIR = dumps

DIFFER_DIR = differ
COMMON_DIR = common

COMMON_OBJECTS = $(shell $(MAKE) -s -C $(COMMON_DIR) curr=$(COMMON_DIR) build='$(BUILD_DIR)' echo_objects)
COMMON_INCLUDES = $(shell $(MAKE) -s -C $(COMMON_DIR) curr=$(COMMON_DIR) echo_includes)
DIFFER_OBJECTS = $(shell $(MAKE) -s -C $(DIFFER_DIR) curr=$(DIFFER_DIR) build='$(BUILD_DIR)' echo_objects)

LDFLAGS += $(shell $(MAKE) -s -C $(COMMON_DIR) curr=$(COMMON_DIR) echo_libs)

EXECUTABLE_DIR = $(BUILD_DIR)/executable

DIFFER_EXEC = $(EXECUTABLE_DIR)/diff.exe

.PHONY: all tree diff common run

all: help

diff: $(DIFFER_EXEC)
	@echo Successfully remade $<

common: compl_common

$(TREE_EXEC): common compl_tree
	@echo --making $@--
	@mkdir -p $(@D)
	@sleep 1
	@$(CC) $(COMMON_OBJECTS) $(TREE_OBJECTS) -o $@ $(LDFLAGS)

$(DIFFER_EXEC): common compl_diff
	@echo --making $@--
	@mkdir -p $(@D)
	@sleep 1
	@$(CC) $(COMMON_OBJECTS) $(DIFFER_OBJECTS) -o $@ $(LDFLAGS)

compl_common:
	@echo $(shell $(MAKE) -s -C $(COMMON_DIR) curr=$(COMMON_DIR) comp='$(CC)' flags='$(CFLAGS)' build='$(BUILD_DIR)')

compl_diff:
	@echo $(shell $(MAKE) -s -C $(DIFFER_DIR) curr=$(DIFFER_DIR) comp='$(CC)' flags='$(CFLAGS)' build='$(BUILD_DIR)' common_incs='$(COMMON_INCLUDES)')

run_diff:
	./$(DIFFER_EXEC)

run_test:
	echo ' (5 + 4) * 5 - 3' | ./$(DIFFER_EXEC)

clean:
	@rm -rf -d $(BUILD_DIR)
	@rm -rf -d $(DUMPS_DIR)
help:
	@echo Use:
	@echo \>make diff\<     to assemble differetiator executable
	@echo \>make run_diff\<     to run differetiator
