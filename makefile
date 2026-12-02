# https://makefiletutorial.com
# no more gemini, time to teach myself how makefiles actually work

# COMMANDS:
# make - compile an executable
# make run - run the program
# make clean - delete all obj files and executable

# header files need to be in include/
# C files need to be in src/

CC = gcc
CFLAGS = -Wall -Wextra -O0 -Isrc -Iinclude -Ishaders -fsanitize=address,undefined -g
LDFLAGS = -lm -fsanitize=address -fsanitize=undefined -g \
-framework Cocoa -framework QuartzCore -framework Metal -framework MetalKit
NAME = program

SHDC = tools/sokol-shdc
SHDC_FLAGS = -l metal_macos -f sokol

src := $(shell find src -name "*.c")
glsl := $(shell find src/shaders -name "*.glsl")
glsl_h := $(glsl:%=%.h)
src_metal := $(shell find src -name "*.m")
obj := $(src:src/%.c=obj/%.o) $(src_metal:src/%.m=obj/%.o)

all: $(NAME)

$(NAME): $(obj)
	$(CC) $(obj) $(LDFLAGS) -o $(NAME)

obj/%.o : src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) $< -o $@

obj/%.o : src/%.m
	@mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) $< -o $@

%.glsl.h : %.glsl
	$(SHDC) -i $< -o $@ $(SHDC_FLAGS)

$(obj): | $(glsl_h)

clean:
	rm -rf obj $(NAME) $(glsl_h)

run: $(NAME)
	./$(NAME)

.PHONY: all clean run