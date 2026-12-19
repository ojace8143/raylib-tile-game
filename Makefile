CC       := cc
RAYLIB   := lib/raylib

CFLAGS   := -std=c99 -Wall -Wextra -O2 -MMD -MP
CPPFLAGS := -I$(RAYLIB)/include -Isrc
LDFLAGS  := -L$(RAYLIB)/lib
LDLIBS   := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET   := game
SRC      := $(shell find src -name '*.c')
OBJ      := $(patsubst src/%.c,build/%.o,$(SRC))
DEPS     := $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $@

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)

run: $(TARGET)
	./$(TARGET)

-include $(DEPS)

.PHONY: all clean run
