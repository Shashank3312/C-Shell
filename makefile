# Makefile

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -g

# Executable name
TARGET = a.out

# Source files
SRCS = main.c display.c input.c hop.c reveal.c syscom.c activites.c proclore.c processes.c io.c pipe.c signal.c aliases.c log.c seek.c Neonate.c iman.c

# Object files
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
