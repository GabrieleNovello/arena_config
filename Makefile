CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS:= -Iinclude
LDFLAGS :=
LDLIBS  :=

SRC := \
	src/arena.c \
	src/main.c

OBJ := $(SRC:.c=.o)

BIN := arena_config.exe

.PHONY: all clean run

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(BIN)
	.\$(BIN)

clean:
	@cmd /c "del /Q $(subst /,\,$(OBJ)) $(BIN) 2>NUL"
