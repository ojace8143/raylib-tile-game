CC       := cc
RAYLIB   := lib/raylib

CFLAGS   := -std=c99 -Wall -Wextra -O2
CPPFLAGS := -I$(RAYLIB)/include -Isrc
LDFLAGS  := -L$(RAYLIB)/lib
LDLIBS   := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET   := game
SRC      := $(wildcard src/*.c)
OBJ      := $(SRC:src/%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build $(TARGET)

run:
	./$(TARGET)

.PHONY: all clean run
