# Compiler
CC = gcc

# Source files
SRCS = coyotefuzz.c mutations.c utils.c sds.c tcp.c

# Output binary name
TARGET = coyotefuzz

# Install location
PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

# Production flags
CFLAGS_PROD = -Wall -Wextra -pedantic -O2

# Debug flags
CFLAGS_DEBUG = -ggdb3 -O0 -DFORTIFY_SOURCE=3 -fsanitize=address -fstack-protector -Wall -Wextra -pedantic

# Default target
all: prod

prod:
	$(CC) -o $(TARGET) $(SRCS) $(CFLAGS_PROD)

debug:
	$(CC) -o $(TARGET) $(SRCS) $(CFLAGS_DEBUG)

clean:
	rm -f $(TARGET)

install: prod
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

