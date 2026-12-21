#!/bin/sh
# Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE)
# mkkit.sh - what an Atari needs to make the manual itself, with STREX and FCap
#
#   sh manual/mkkit.sh shots DEST [LANG]       the screenshot kit, for MKSHOTS.REX
#   sh manual/mkkit.sh manual DEST [LANG|all]  the manual kit, for MKMANUAL.REX
#
# Run from the EdWord source folder. LANG: en (the default), de, es, it, fr.
#
# shots: EdWord's screenshot build ("make EDDEMO=1", as EDSHOTS.PRG), its
#   resource files and dictionaries, DEMO.SCR (manual/demo.scr; DEMO=tc for
#   demo_tc.scr, the colour themes on a high-colour screen), DEMO.RTF,
#   LIGHT.PNG, NOTES.TXT, an EDWORD.INF in that language, and MKSHOTS.REX.
#   Needs the m68k-atari-mint cross compiler, a host C compiler and Python 3
#   (Pillow only to draw LIGHT.PNG afresh; manual/LIGHT.PNG is used without).
#   e.g. sh manual/mkkit.sh shots ~/bin/emulator/Atari/Drives/ST-MTOS-XGDOS/APPS/EDWORD/MANSHOTS
#   then on the Atari: rx C:\APPS\EDWORD\MANSHOTS\MKSHOTS.REX C:\APPS\EDWORD\MANSHOTS
#
# manual: MANUALxx.MD and MANUALxx.CFG (manual/mkmd.py) and MKMANUAL.REX.
#   Copy the screenshots' SHOTS folder (with SHOTS.TXT) into DEST.
#   e.g. sh manual/mkkit.sh manual <MagiC drive>/APPS/EDWORD/MANUAL all
#   then, with EdWord running: rx C:\APPS\EDWORD\MANUAL\MKMANUAL.REX EN C:\APPS\EDWORD\MANUAL
set -e
WHAT=$1
DEST=$2
L=${3:-en}
[ -n "$DEST" ] || { sed -n '3,9p' "$0"; exit 1; }
case $L in en) n=0;; de) n=1;; es) n=2;; it) n=3;; fr) n=4;; all) n=0;; *) echo "language: en de es it fr"; exit 1;; esac
mkdir -p "$DEST"

case $WHAT in
shots)
    WORK=${WORK:-/tmp/edword-shotkit}
    HOSTSRC="doc.c layout.c edit.c undo.c docops.c rtf.c pdf.c pagedraw.c raster.c img.c thes.c charset.c text.c codes.c spell.c md.c fwp.c protext.c chart.c prt.c"
    mkdir -p $WORK
    make EDDEMO=1 OBJDIR=$WORK/obj TARGET=$WORK/EDDEMO.PRG
    cc -O2 -I. -o $WORK/mkdemo manual/mkdemo.c $HOSTSRC
    cp $WORK/EDDEMO.PRG "$DEST/EDSHOTS.PRG"   # its own name: MagiC tops a running EDWORD instead of starting another
    rm -f "$DEST/EDWORD.PRG" 2>/dev/null || true
    cp EDWORD*.RSC dict/EDWORD.DIC dict/EDWORD.THS "$DEST/"
    if [ "$DEMO" = tc ]; then cp manual/demo_tc.scr "$DEST/DEMO.SCR"; else cp manual/demo.scr "$DEST/DEMO.SCR"; fi
    $WORK/mkdemo "$DEST/DEMO.RTF"
    # the sample picture: drawn with Pillow if it's there, else the copy kept here
    python3 manual/mkimg.py "$DEST/LIGHT.PNG" 2>/dev/null || cp manual/LIGHT.PNG "$DEST/LIGHT.PNG"
    printf 'Notes from the committee meeting\r\n\r\nThe meeting agreed to buy new oars\r\nand to mend the slipway before the\r\nopen day in April.\r\n' > "$DEST/NOTES.TXT"
    printf 'language=%d\r\nspelllang=0\r\ntheme=0\r\nrulers=1\r\n' $n > "$DEST/EDWORD.INF"    # the rulers in every picture
    cp manual/MKSHOTS.REX "$DEST/"
    echo "screenshot kit in $DEST"
    ;;
manual)
    python3 manual/mkmd.py $L "$DEST"
    cp manual/MKMANUAL.REX "$DEST/"
    [ -d "$DEST/SHOTS" ] || echo "now copy the screenshots' SHOTS folder (with SHOTS.TXT) into $DEST"
    echo "manual kit in $DEST"
    ;;
*)
    sed -n '3,9p' "$0"; exit 1
    ;;
esac
