# Electrostatic - build with:  make        (needs a C99 compiler and raylib)
#
#   make                    build build/electrostatic
#   make run                build and run
#   make test               run the physics tests (no raylib needed)
#   make install            install to $(PREFIX) (default /usr/local)
#   make RAYLIB_DIR=/path   use a raylib that has include/ and lib/ below /path
#   make clean

CC      ?= cc
PREFIX  ?= /usr/local
CFLAGS  ?= -O2
CFLAGS  += -std=c99 -Wall -Wextra -pedantic

ASSET_DIR := $(PREFIX)/share/electrostatic/assets
CPPFLAGS  += -Isrc -DELECTROSTATIC_ASSET_DIR='"$(ASSET_DIR)"'

BUILD := build
TARGET := $(BUILD)/electrostatic

PHYSICS_SRC := src/physics/charges.c src/physics/charge_distribution.c
VIS_SRC     := src/visualization/colors.c src/visualization/numbers.c \
               src/visualization/screen.c src/visualization/simulation.c
SRC         := src/main.c $(PHYSICS_SRC) $(VIS_SRC)
OBJ         := $(SRC:%.c=$(BUILD)/obj/%.o)

# --- raylib ---------------------------------------------------------------
ifdef RAYLIB_DIR
  CPPFLAGS += -I$(RAYLIB_DIR)/include
  LDFLAGS  += -L$(RAYLIB_DIR)/lib
  RAYLIB_LIBS :=
else
  CPPFLAGS    += $(shell pkg-config --cflags raylib 2>/dev/null)
  RAYLIB_LIBS := $(shell pkg-config --libs raylib 2>/dev/null)
endif

ifeq ($(strip $(RAYLIB_LIBS)),)
  ifeq ($(OS),Windows_NT)
    RAYLIB_LIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
  else ifeq ($(shell uname -s),Darwin)
    RAYLIB_LIBS := -lraylib -framework IOKit -framework Cocoa -framework OpenGL
  else
    RAYLIB_LIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
  endif
endif

LDLIBS += $(RAYLIB_LIBS) -lm

# --- targets --------------------------------------------------------------
.PHONY: all run test install uninstall clean

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD)/obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

$(BUILD)/test_physics: tests/test_physics.c $(PHYSICS_SRC) src/visualization/numbers.c
	@mkdir -p $(BUILD)
	$(CC) -Isrc $(CFLAGS) -o $@ $^ -lm

test: $(BUILD)/test_physics
	./$(BUILD)/test_physics

install: $(TARGET)
	install -d $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(ASSET_DIR)
	install -m 755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/electrostatic
	install -m 644 assets/* $(DESTDIR)$(ASSET_DIR)/

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/electrostatic
	rm -rf $(DESTDIR)$(PREFIX)/share/electrostatic

clean:
	rm -rf $(BUILD)

-include $(OBJ:.o=.d)
