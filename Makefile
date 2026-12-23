CC = clang
CFLAGS = -std=c11 -Wall -Wextra -pedantic -fno-strict-aliasing
TARGET = pattern_printer
SOURCE = pattern_printer.c

.PHONY: run clean

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: water

foo: foo.c
	$(CC) -std=c11 -Wall -Wextra -pedantic -O3 $< -o $@ $$(pkg-config --cflags --libs fftw3) -lm

water: foo
	MPLBACKEND=Agg ./foo
