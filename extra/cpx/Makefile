# FCOLOUR.CPX - the system's colours, with EdWord's themes
#
#   make            FCOLOUR.CPX (needs python3 for mkcpx.py)
#   make clean
#
# Built with the MiNT cross gcc (m68k-atari-mint-gcc, or the ELF one with
# CROSS=m68k-atari-mintelf-) but no C library: -mshort makes int 16 bits
# as XControl (Turbo C) expects, and D2/A2 stay out of gcc's hands because
# XControl, the AES and the VDI may change them.
#
# MIT licence, (c) 2026 Francis C Bullen

CROSS  ?= m68k-atari-mint-
CC      = $(CROSS)gcc
STRIP   = $(CROSS)strip
CFLAGS  = -m68000 -mshort -O2 -fomit-frame-pointer -ffixed-d2 -ffixed-a2 \
          -fno-builtin -ffreestanding -Wall
LDFLAGS = -m68000 -mshort -nostdlib -nostartfiles
OBJ     = build/cpxstart.o build/fcolour.o build/gemlite.o

all: FCOLOUR.CPX

FCOLOUR.CPX: build/fcolour.prg mkcpx.py
	python3 mkcpx.py build/fcolour.prg $@

# cpxstart.o first: XControl starts at the first byte, and CPX_Save
# writes to the start of the DATA segment (its save_area)
build/fcolour.prg: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) -lgcc
	$(STRIP) $@

build/%.o: src/%.c src/gemlite.h | build
	$(CC) $(CFLAGS) -c -o $@ $<

build/%.o: src/%.S | build
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p build

clean:
	rm -rf build FCOLOUR.CPX

.PHONY: all clean
