/* MKSHOTS.REX - the manual's screenshots, taken by FCap
 *
 *   rx MKSHOTS.REX [kit] [fcap]
 *
 * kit:  the folder manual/mkkit.sh made (default: this script's folder,
 *       or C:\APPS\EDWORD\MANSHOTS):
 *       EdWord's screenshot build (EDSHOTS.PRG made with "make EDDEMO=1"),
 *       its resource files and dictionaries, DEMO.SCR, DEMO.RTF, LIGHT.PNG
 *       and NOTES.TXT.
 * fcap: FCAP.PRG (default C:\APPS\FCAP\FCAP.PRG), started if it isn't
 *       running.
 *
 * The screenshot build runs DEMO.SCR by itself: it opens the demonstration
 * document, the menus and the dialogs in turn, and has FCap save the screen
 * at each step. The pictures go to kit\SHOTS as SHOT0001.IMG, SHOT0002.IMG
 * and so on, and SHOTS.TXT says which is which ("SHOT0001.IMG main"); the
 * names are the ones the manual's source uses (![main] ...). When it has
 * finished it writes SHOTS\DONE and quits. This script only starts it (and
 * FCap): it ends at once, so its window doesn't stay in front of EdWord.
 *
 * Close other programs' windows first: the screenshots show the whole
 * screen. The screen mode is the one the pictures have (640x400 in black
 * and white on an ST, colour on a Falcon, TT or under MagiC).
 *
 * Copyright (c) 2026 Francis C Bullen. MIT licence (see LICENSE).
 */
options results
options failat 10
parse arg kit fcap .
parse source . . . me .                         /* where this script is */
here = ''
if lastpos('\', me) > 0 then here = left(me, lastpos('\', me) - 1)
if kit = '' & here ~= '' then if exists(here'\EDSHOTS.PRG') then kit = here
if kit = '' then kit = 'C:\APPS\EDWORD\MANSHOTS'
if fcap = '' then fcap = 'C:\APPS\FCAP\FCAP.PRG'
if right(kit, 1) = '\' then kit = left(kit, length(kit) - 1)

if ~exists(kit'\EDSHOTS.PRG') | ~exists(kit'\DEMO.SCR') then do
    say 'No screenshot kit in' kit '(make it with manual/mkkit.sh)'
    exit 10
end

/* FCap, for the pictures */
if ~show('P', 'FCAP.1') then do
    if ~exists(fcap) then do
        say 'FCap is not running and' fcap 'is not there'
        exit 10
    end
    address command 'RUN' fcap
    call time 'R'                               /* by the clock: DELAY may come back early */
    do until show('P', 'FCAP.1') | time('E') > 20
        call delay 25
    end
    if ~show('P', 'FCAP.1') then do
        say 'FCap did not start'
        exit 10
    end
end

/* the screenshot build: it runs on its own, so this script ends here
   (while a script runs, RX keeps its window in front, where it would be
   in the pictures; once it has ended, EdWord's window covers it) */
address command 'RUN' kit'\EDSHOTS.PRG'
if rc ~= 0 then do
    say 'Could not start' kit'\EDSHOTS.PRG'
    exit 10
end
say 'The screenshot build is running: leave the mouse and keyboard alone'
say 'until it quits. The pictures go to' kit'\SHOTS, SHOTS.TXT names them,'
say 'and SHOTS\DONE is written at the end. Then copy that SHOTS folder to'
say 'the manual''s folder for MKMANUAL.REX.'
exit 0
