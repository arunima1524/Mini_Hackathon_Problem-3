CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -O2
TARGET = result_processing

all: $(TARGET)

$(TARGET): result_processing.c
	$(CC) $(CFLAGS) result_processing.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET) < sample_input.txt

clean:
	rm -f $(TARGET) $(TARGET).exe
