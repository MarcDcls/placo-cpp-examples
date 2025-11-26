PLACO_DIR := ../placo

OUT_DIR := out

PKG_LIST := eigen3 pinocchio eigenpy placo
PKG_CFLAGS := $(shell for p in $(PKG_LIST); do pkg-config --cflags $$p 2>/dev/null || true; done)
PKG_LIBS   := $(shell for p in $(PKG_LIST); do pkg-config --libs   $$p 2>/dev/null || true; done)

INCLUDES := -I$(PLACO_DIR)/src -I$(PLACO_DIR)/build $(PKG_CFLAGS)
PLACO_SO := $(PLACO_DIR)/build/liblibplaco.so

LDFLAGS := $(PKG_LIBS) $(PLACO_SO) -Wl,-rpath,$(PLACO_DIR)/build/

CC := g++
CFLAGS := -Wall -Wextra -O2 $(INCLUDES)

all: make_dir $(OUT_DIR)/6axis_basic

make_dir:
	mkdir -p $(OUT_DIR)

$(OUT_DIR)/6axis_basic: 6axis_basic.cpp
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -rf $(OUT_DIR)