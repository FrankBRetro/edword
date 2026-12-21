/* MKMANUAL.REX - EdWord makes its own manual
 *
 *   rx MKMANUAL.REX [lang] [folder] [font]
 *
 * lang:   EN (the default), DE, ES, IT or FR
 * folder: where the manual is made (default: this script's folder, or
 *         C:\APPS\EDWORD\MANUAL). It needs
 *         MANUALxx.MD and MANUALxx.CFG, made from the manual's source by
 *         manual/mkmd.py (manual/mkkit.sh puts them there), and the
 *         screenshots in SHOTS with SHOTS.TXT, as MKSHOTS.REX leaves them
 *         (the ST's, in high resolution); the colour ones the manual shows
 *         in SHOTS\FALCON (256 colours) and SHOTS\MAGIC (true colour), each
 *         a SHOTS folder of MKSHOTS.REX's with its SHOTS.TXT.
 * font:   a GDOS font for the text (the start of its name, e.g. Dutch or
 *         Swiss), instead of EdWord's default one. In the PDF the text is in
 *         the standard font nearest it: Times for a serif one, Helvetica for
 *         the others; the system font (no GDOS) becomes Courier.
 *
 * EdWord must be running (it has the port EDWORD.1). The script opens the
 * Markdown, makes the title big, puts in each screenshot where its marker
 * is, as a picture that moves with its caption, puts in the table of
 * contents, the header (title on the left, chapter on the right) and the
 * page numbers, then saves MANUALxx.EWR and writes MANUALxx.PDF with
 * searchable text and 300 dpi pictures. The screenshots stay linked to
 * their files, so the .EWR is small and they are read as they are drawn.
 *
 * Copyright (c) 2026 Francis C Bullen. MIT licence (see LICENSE).
 */
options results
options failat 10                               /* rc 5 (not found) is no failure here */
parse arg lang dir font .
lang = upper(lang)
if lang = '' then lang = 'EN'
parse source . . . me .                         /* where this script is */
here = ''
if lastpos('\', me) > 0 then here = left(me, lastpos('\', me) - 1)
if dir = '' & here ~= '' then if exists(here'\MANUAL'lang'.MD') then dir = here
if dir = '' then dir = 'C:\APPS\EDWORD\MANUAL'
if right(dir, 1) = '\' then dir = left(dir, length(dir) - 1)
md = dir'\MANUAL'lang'.MD'
cfg = dir'\MANUAL'lang'.CFG'
shots = dir'\SHOTS'
if ~exists(md) then do
    say 'No' md '(make it with manual/mkmd.py or manual/mkkit.sh)'
    exit 10
end
if ~show('P', 'EDWORD.1') then do
    say 'Start EdWord first: this script works through its port, EDWORD.1'
    exit 10
end

/* the title, from the .CFG (in the ST's characters) */
title = 'EdWord'
pdftitle = 'EdWord'
if open('cfg', cfg, 'R') then do
    do while ~eof('cfg')
        parse value readln('cfg') with key '=' val
        if key = 'title' then title = val
        if key = 'pdftitle' then pdftitle = val
    end
    call close 'cfg'
end

/* the screenshots: "SHOT0001.IMG main" in SHOTS\SHOTS.TXT; the colour ones
   the manual asks for as name@falcon or name@magic in SHOTS\FALCON and
   SHOTS\MAGIC */
n = 0
call read_shots shots, ''
sets = 'FALCON MAGIC'
do s = 1 to words(sets)
    set = word(sets, s)
    if ~read_shots(shots'\'set, '@'translate(set, 'abcdefghijklmnopqrstuvwxyz', 'ABCDEFGHIJKLMNOPQRSTUVWXYZ')) then
        say 'No' shots'\'set'\SHOTS.TXT: the pictures from the' set 'are left out'
end
if n = 0 then say 'No screenshots listed in' shots'\SHOTS.TXT: the manual will have none'

address 'EDWORD.1'
call rxwindow 'BAR'
call progress 0, n + 4, 'Opening' md
'OPEN' md
if rc ~= 0 then do
    say 'EdWord could not open' md
    exit 10
end
if font ~= '' then do                            /* the text's font (code stays as it is) */
    'FONTSWAP DEFAULT' font
    if rc ~= 0 then say 'No font called' font '- the default one stays'
end

/* the cover: the title and subtitle big */
'CURSOR START'
'FINDTEXT @@T1@@'
if rc = 0 then do
    'ERASE'
    'SELECTPARA'
    'FONTSIZE 36'
end
'CURSOR START'
'FINDTEXT @@T2@@'
if rc = 0 then do
    'ERASE'
    'SELECTPARA'
    'FONTSIZE 18'
end

/* each screenshot where its marker is: above its caption, moving with it */
placed = 0
do i = 1 to n
    call progress i, n + 4, 'Picture' name.i
    'CURSOR START'
    'FINDTEXT "@@PIC:'name.i'@@ "'
    if rc ~= 0 then iterate                     /* not in this manual */
    'ERASE'
    'PICTURE' file.i 'LINK'
    if rc ~= 0 then do
        say 'Could not load' file.i '('name.i')'
        iterate
    end
    'PICTURESIZE 130'                           /* 13 cm wide, in proportion */
    'PICTUREANCHOR'
    placed = placed + 1
end
'PICTURESELECT 0'
missing = 0
'CURSOR START'
do forever                                      /* markers no screenshot was taken for: */
    'FINDTEXT @@PIC:'                           /* the caption goes, with its paragraph */
    if rc ~= 0 then leave
    missing = missing + 1
    'SELECTPARA RETURN'
    'ERASE'
end

/* the contents, header and footer */
call progress n + 1, n + 4, 'Contents'
'CURSOR START'
'FINDTEXT @@TOC@@'
if rc = 0 then do
    'ERASE'
    'MENU TOC'
end
'HEADER "'title'{|}{chapter}" 8 NOTFIRST'
'FOOTER "{page}" CENTRE 9 NOTFIRST'
'MENU TOC'                                      /* the page numbers again, with the pictures in */

/* save it, and the PDF */
call progress n + 2, n + 4, 'Saving'
'SAVEAS' dir'\MANUAL'lang'.EWR'
call progress n + 3, n + 4, 'PDF'
'PDFTITLE "'pdftitle'"'
'PDFAUTHOR "Francis C Bullen"'
'PDF' dir'\MANUAL'lang'.PDF TEXT 300'
ok = rc
call progress n + 4, n + 4, 'Done'
call rxwindow 'SHOW'
say placed 'screenshots placed;' missing 'left out (no screenshot).'
if ok = 0 then say 'Written:' dir'\MANUAL'lang'.PDF and .EWR'
else say 'The PDF could not be written ('rc')'
exit ok

/* a SHOTS.TXT's pictures, their names with suffix (@falcon...); 0 if none */
read_shots: procedure expose n file. name.
    parse arg dir, suffix
    if ~open('list', dir'\SHOTS.TXT', 'R') then return 0
    do while ~eof('list')
        parse value readln('list') with f nm .
        if nm ~= '' then do
            n = n + 1
            file.n = dir'\'f
            name.n = nm || suffix
        end
    end
    call close 'list'
    return 1
