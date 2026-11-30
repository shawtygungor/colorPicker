CC         ?= gcc
CFLAGS     ?= -O2 -Wall -Wextra
PKG_CFLAGS := $(shell pkg-config --cflags libsystemd)
PKG_LIBS   := $(shell pkg-config --libs libsystemd)

PREFIX     ?= $(HOME)/.local
BINDIR     := $(PREFIX)/bin

TARGET     := colorPick
SRCS       := main.c

.PHONY: all install uninstall clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(PKG_CFLAGS) $(LDFLAGS) -o $@ $^ $(PKG_LIBS) $(LDLIBS)

install: $(TARGET)
	install -Dm755 $(TARGET) $(BINDIR)/$(TARGET)

uninstall:
	rm -f $(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET)
