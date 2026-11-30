CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SRC = src/tokenizer.c src/parser.c
TEST_SRC = tests/test_calculator.c

TARGET = calculator
TEST_TARGET = test_calculator

all: $(TARGET)

$(TARGET): src/main.c $(SRC)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $(TARGET)

test: $(TEST_SRC) $(SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) $(SRC) -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
