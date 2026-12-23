CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
SOURCES = battle_low_8.c
HEADERS = battle_low_8.h ../battle_low_2/battle_low_2.h ../pokemon_constructor/pokemon_constructor.h

.PHONY: all test clean
all: build/test_battle_low_8
build/test_battle_low_8: $(SOURCES) $(HEADERS) test_battle_low_8.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) test_battle_low_8.c $(LDFLAGS) $(LDLIBS) -o $@
test: build/test_battle_low_8
	./build/test_battle_low_8
clean:
	rm -f build/test_battle_low_8
