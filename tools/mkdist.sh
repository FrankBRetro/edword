#!/bin/sh
# Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE)
# mkdist.sh - DIST: EdWord for every processor and language, each file once,
# and all of it in EDWORD-<version>.zip to upload ("make dist" runs it)
#
#   DIST/EDWORD/        ready to copy to an Atari as it is: the 68000 program
#                       (it runs on any ST, STE, TT or Falcon), EdWord Lite
#                       (EDWLITE.PRG, with the EDWORDxx.LNG files of its
#                       other languages), the resource files of every
#                       language, the English dictionary and thesaurus, the
#                       English manual, the licences
#   DIST/CPU/<cpu>/     EDWORD.PRG for a faster processor, to put in its place:
#                       030 (68030), 030F (68030 with an FPU), 040 (68040 or
#                       68060), CF (ColdFire, the FireBee)
#   DIST/LANG/<lang>/   to add for another language: its manual and spelling
#                       dictionary, and an EDWORD.INF that starts EdWord in it
#                       (DE, ES, IT, FR; CS, Czech, has no manual yet and
#                       needs a Czech system font)
#   DIST/TEST/          EDWTEST.PRG, the test build (see README.TXT)
#   DIST/EXTRA/CPX/     FCOLOUR.CPX, a Colour Setup CPX with EdWord's themes
#                       for the whole system, and FCOLOUR.TXT
#   DIST/EXTRA/STREX/   STREX.TXT, EdWord's STREX (ARexx-style) commands, and
#                       example scripts
#   DIST/README.TXT     the same in short
set -e
cd "$(dirname "$0")/.."
ver=$(sed -n 's/^#define ED_VERSION "\([^"]*\)".*/\1/p' gemui.h)
rm -rf DIST
mkdir -p DIST/EDWORD
cp EDWORD.PRG EDWORD.RSC EDWORDDE.RSC EDWORDES.RSC EDWORDIT.RSC EDWORDFR.RSC EDWORDCS.RSC DIST/EDWORD/
cp dict/EDWORD.DIC dict/EDWORD.THS dict/COPYING.DIC dict/COPYING.THS manual/MANUALEN.PDF DIST/EDWORD/
cp LICENSE DIST/EDWORD/LICENSE.TXT
# EdWord Lite, for a machine with little memory, and its languages
cp EDWLITE.PRG EDWORDDE.LNG EDWORDES.LNG EDWORDIT.LNG EDWORDFR.LNG EDWORDCS.LNG DIST/EDWORD/
for cpu in 030 030F 040 CF; do
    mkdir -p DIST/CPU/$cpu
    cp EDW$cpu.PRG DIST/CPU/$cpu/EDWORD.PRG
done
mkdir -p DIST/TEST
cp EDWTEST.PRG DIST/TEST/
mkdir -p DIST/EXTRA/CPX
cp extra/cpx/FCOLOUR.CPX extra/cpx/FCOLOUR.TXT DIST/EXTRA/CPX/
mkdir -p DIST/EXTRA/STREX
cp extra/strex/STREX.TXT extra/strex/*.REX DIST/EXTRA/STREX/
n=1
for lang in DE ES IT FR CS; do
    d=DIST/LANG/$lang
    mkdir -p $d
    cp dict/EDWORD$lang.DIC $d/
    [ -f manual/MANUAL$lang.PDF ] && cp manual/MANUAL$lang.PDF $d/
    printf 'language=%d\r\nspelllang=%d\r\n' $n $n > $d/EDWORD.INF
    n=$((n + 1))
done
printf '%s\r\n' "EdWord $ver for Atari compatible computers" "" \
  "EDWORD      Copy this folder to your Atari and run EDWORD.PRG. It runs on" \
  "            any ST, STE, Mega ST, TT or Falcon, in the language TOS is" \
  "            set to (with English spelling)." \
  "            EDWLITE.PRG is EdWord Lite, for an ST with little memory" \
  "            (1 MB, or 4 MB with GDOS): it reads its dictionary from" \
  "            disk as it goes, saves only EdWord's own files, and has no" \
  "            PDF export (print to XGDOS's PDF instead), clipboard slots," \
  "            colour themes or file selector of its own." \
  "CPU\\030     Faster versions: copy the EDWORD.PRG for your processor over" \
  "CPU\\030F    the one in EDWORD - 030 for a 68030, 030F for a 68030 with" \
  "CPU\\040     an FPU, 040 for a 68040 or 68060, CF for a FireBee." \
  "CPU\\CF" \
  "LANG\\DE     Another language: copy its files into EDWORD. EDWORD.INF" \
  "LANG\\ES     starts EdWord in that language (copy it only the first time:" \
  "LANG\\IT     it holds your settings afterwards)." \
  "LANG\\FR     (CS, Czech, needs a Czech system font with the" \
  "LANG\\CS     Kamenicky letters, and has no manual yet.)" \
  "TEST        EDWTEST.PRG: a test. Put it in EDWORD and run it: it goes" \
  "            through every menu command, types in each view, saves," \
  "            exports and loads (in EDWORD\\EDTEST), then quits. What it" \
  "            did is in EDWORD\\EDTEST.LOG; the last line says DONE." \
  "EXTRA\\CPX   FCOLOUR.CPX: Colour Setup for the Control Panel, with" \
  "            EdWord's themes for the whole system's menus and 3D look." \
  "            Copy it to your CPX folder; FCOLOUR.TXT tells you more." \
  "EXTRA\\STREX STREX scripting (ARexx for the Atari): EdWord's commands" \
  "            in STREX.TXT, and example scripts to run with RX. Needs" \
  "            STREX's REXXD under MultiTOS, XaAES or MagiC; not in Lite." > DIST/README.TXT
chmod -R u+w DIST
zip=EDWORD-$ver.zip
rm -f EDWORD-*.zip
if command -v zip >/dev/null; then zip -qr -9 $zip DIST
else python3 -m zipfile -c $zip DIST; fi
echo "DIST: $(du -sk DIST | cut -f1) KB; $zip"
