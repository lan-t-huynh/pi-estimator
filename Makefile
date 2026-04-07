CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lm
TARGET = project

OBJS = main.o montecarlo_method.o trapezoid_method.o
BINARIES = $(TARGET) montecarlo main a.out

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

main.o: main.c methods.h
	$(CC) $(CFLAGS) -c main.c

montecarlo_method.o: montecarlo_method.c methods.h
	$(CC) $(CFLAGS) -c montecarlo_method.c

trapezoid_method.o: trapezoid_method.c methods.h
	$(CC) $(CFLAGS) -c trapezoid_method.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(BINARIES) $(OBJS)