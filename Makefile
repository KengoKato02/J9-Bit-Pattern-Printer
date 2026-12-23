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
