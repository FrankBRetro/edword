# EdWord 3.4 - a GDOS word processor for the Atari ST

(also for PC GEM on DOS, macOS, the Amiga and Windows: see below)

Runs in ST medium and ST high resolution (and any mode 640 pixels wide or
more). Written in C for `m68k-atari-mint-gcc` + gemlib. 

The full user documentation of the Atari version, with screenshots of a
256-colour screen, is in `manual/MANUALEN.PDF` (also `MANUALDE`, `MANUALES`,
`MANUALIT` and `MANUALFR`); it says which features need 16, 256 or high
colour. The other versions are described in this file.

## Installing
Copy `EDWORD.PRG`, its resource files (`EDWORD.RSC`, `EDWORDDE.RSC`,
`EDWORDES.RSC`, `EDWORDIT.RSC`, `EDWORDFR.RSC`, `EDWORDCS.RSC`), `dict/EDWORD.DIC`,
`dict/EDWORD.THS` and the manuals into one folder, with the spelling dictionaries for the other languages you want
(`EDWORDDE.DIC`, `EDWORDES.DIC`, `EDWORDIT.DIC`, `EDWORDFR.DIC`, `EDWORDCS.DIC`). Load GDOS first (SpeedoGDOS, FSMGDOS, NVDI, FontGDOS, AMCGDOS, XGDOS or
G+Plus); without it you only get the system font.

For an ST with little memory there is **EdWord Lite** (`EDWLITE.PRG`, see
below); it goes in the same folder with the language files
`EDWORDDE.LNG`, `EDWORDES.LNG`, `EDWORDIT.LNG`, `EDWORDFR.LNG` and
`EDWORDCS.LNG`.

### Versions for faster processors
`EDWORD.PRG` runs on every Atari. For faster machines there are versions
compiled for their processor, used in its place (rename it to `EDWORD.PRG`
or keep its name; it finds its dictionaries the same way):

| Program | For |
|---|---|
| `EDWORD.PRG` | any ST, STE, Mega, TT, Falcon (68000 and up) |
| `EDW030.PRG` | 68030 (or 68020) without an FPU: Falcon, accelerated STs |
| `EDW030F.PRG` | 68030 with a 68881/68882 FPU: TT, Falcon with FPU |
| `EDW040.PRG` | 68040 or 68060 with its FPU: CT60/CT63, Milan, Hades |
| `EDWCF.PRG` | ColdFire V4e: FireBee |

Each one checks the processor (and FPU) as it starts; on one it can't run on
it says so in an alert and quits, instead of crashing. EdWord's work is in
whole numbers, so the gain is in the faster instructions rather than the
FPU.

## New in 3.5

- **Long file names.** With an AES that gives them (the new EmuTOS AES
  with SpriNT), the file selector hands EdWord long names such as "My
  first long file name.txt", on drives that take them. EdWord says it can
  take them only to an AES 4 or later, so TOS 1.04 and 2.06 behave as
  before. EdWord's own file selector window lists long names too (with
  Dopendir and Dreaddir; Fsfirst on plain TOS), and takes one typed in.
  The name EdWord suggests when saving is the document's whole name on
  such a drive, and an 8.3 one (MY_FIRST.EWR) on a TOS drive. Each name
  given when EdWord starts is opened, spaces and all. A folder and name
  together may be 126 characters long.
- **The desktop sees new files.** After saving, exporting or writing a
  PDF, EdWord tells the desktop (SH_WDRAW, with an AES 4 or later), so a
  window of that folder shows the file at once.
- **PDFs with real text.** The PDF can now hold the text as text, in the
  standard PDF fonts (Helvetica, Times and Courier, chosen to match each
  GDOS font). It can be searched, selected and copied, stays sharp at any
  zoom, and the file is several times smaller. Each word goes where the
  layout put it, stretched or squeezed to the width it has on screen, so
  nothing moves. Pictures, drawings and charts are still pictures, at the
  PDF resolution. *PDF text: Searchable, in standard fonts* in the Export
  window and the Preferences (on by default) chooses this; off, each page
  is a picture of the screen's own fonts, as before.
- **Bookmarks and links in every PDF:** the headings become the PDF's
  bookmarks (the outline in a reader's sidebar), each entry of a table of
  contents links to its heading, and the file has a title (the first
  heading, or `PDFTITLE`) and an author (`PDFAUTHOR`).
- **Pictures that move with the text.** *Moves with the text* in a
  picture's or drawing's properties ties it to the paragraph below it: it
  sits at the top of that paragraph, across the column, and moves with
  it, to the next page if it doesn't fit, and a heading stays with it. A
  marker of no width in the paragraph carries it, so undo, cut and paste
  and the codes view (`[Picture n]`) treat it like any other character;
  deleting the marker hides the picture, and undo brings it back.
- **More pictures, linked to their files.** 64 pictures and drawings per
  document (32 in EdWord Lite and on Workbench 1.3). Copies of a
  document's settings for undo and layout now hold only the pictures it
  has. A picture can be kept as a link to its file (`PICTURE name LINK`):
  the document saves where the file is, not the picture, and EdWord reads
  it when it is drawn, letting go of the ones not drawn for longest when
  they take more than a third of the free memory.
- **Headers and footers in parts:** `{|}` divides one into a left and a
  right part (or, twice, left, centre and right), and `{chapter}` is the
  first-level heading the page is in: `Manual{|}{chapter}`, say.
- **EdWord can make its own manual** on an Atari, with STREX and FCap:
  `manual/mkkit.sh shots DEST` puts the screenshot build (`make EDDEMO=1`,
  which now has FCap take its pictures when FCap is running) and
  `MKSHOTS.REX` in DEST; `manual/mkkit.sh manual DEST all` puts each
  manual's source as Markdown (`manual/mkmd.py`) and `MKMANUAL.REX` there.
  `MKMANUAL.REX` opens the Markdown in EdWord, puts in the screenshots,
  the contents, header and page numbers, and writes the PDF. More script
  commands for it: `MENU name` (any menu command), `FINDTEXT text`,
  `CURSOR START|END|LINESTART`, `SELECTPARA [RETURN]`, `FONT name`,
  `FONTSWAP old new`, `HEADER`/`FOOTER "text" [LEFT|CENTRE|RIGHT] [size]
  [FIRST|NOTFIRST]`.
- **Scripts:** `PDF name [TEXT|PICTURES] [SCREEN|150|300|600|1200]`
  writes a PDF without the dialog; `PDFTITLE`, `PDFAUTHOR`;
  `PICTURE name LINK`; `PICTUREANCHOR [OFF]` makes the selected picture
  move with the cursor's paragraph. With these, a script can build a
  manual: text, screenshots and all, then its PDF.

## New in 3.4

- **STREX scripting.** The full Atari versions (not EdWord Lite, not PC
  GEM) have a STREX port, `EDWORD.1` (`EDWORD.2` for a second copy...).
  STREX is an ARexx-style language for the Atari, and the commands are the
  Amiga version's ARexx commands: `NEW`, `OPEN [name]`, `SAVE`,
  `SAVEAS [name]`, `CLOSE`, `PRINT`, `QUIT [FORCE]`, `CUT`, `COPY`, `PASTE`,
  `ERASE`, `UNDO`, `REDO`, `SELECTALL`, `FIND`, `FINDNEXT`, `HELP`,
  `ABOUT`, `ACTIVATE`, `DEACTIVATE`, `TEXT text`, `NEWLINE`,
  `GOTOPAGE n`, `PREVPAGE`, `NEXTPAGE`, `PDF`, and `FILENAME`, `VERSION`
  and `PUBSCREEN` with results. Return codes are ARexx's (0, 5, 10, 20).
  On the Atari `HELP` returns 5 (no online help), `PUBSCREEN` returns an
  empty string, and `ACTIVATE`/`DEACTIVATE` move EdWord's window. It needs
  STREX's `REXXD.PRG` running under MultiTOS, XaAES, MagiC or Geneva.
  `extra/strex/` (in the package: `EXTRA\STREX`) has `STREX.TXT` and
  example scripts: `HELLO`, `LETTER`, `INFO`, `CONVERT` (to `.EWR`),
  `GOTO` and `LOGO`. `rexxst.h` and `rxsdk.c` come from STREX's SDK.
- **`TEXT` puts the whole text in at once,** laid out and drawn once
  rather than a keystroke at a time, so long texts go in quickly; a
  newline (`'0a'x`) in it starts a new paragraph. **`FONTSIZE n`** sets the
  size in points for what's typed next, or for the selection (Atari and
  Amiga).
- **`PRINT NOW`** prints the whole document at once, without the print
  dialog, so a script can print (with XGDOS, a numbered PDF file).
  `PRINT NOW 150` prints at no more than 150 dpi, and `PRINT NOW LOW` at
  the lowest (the screen's), which is much quicker. `PRINT` alone still
  opens the dialog.
- **Pictures from scripts** (Atari only so far): `PICTURE [name]` inserts
  one (RESULT: its number), and `PICTURESELECT n`, `PICTURESIZE w [h]`,
  `PICTUREPOS x y`, `PICTUREWRAP NONE|BOX|SHAPE`, `PICTUREINFO` and
  `PICTUREDELETE` work on the selected one, in millimetres.
- **The port is optional at run time:** without MiNT, MagiC or Geneva (or
  with a single-tasking AES, or `STREX=OFF` set) EdWord has no port and
  makes no STREX calls, so the same EDWORD.PRG runs on plain TOS.
- Script commands go to the document the script last worked on even
  when another program's window is in front (on MagiC `TEXT`, `PICTURE`
  and the rest failed then).
- **Amiga:** the picture commands in the ARexx port too.

## New in 3.2.0 and 3.3.0

- **Colour themes for the whole system** (Atari and PC GEM, palette
  screens): Colour Theme's "Theme the system's menus and 3D look too"
  gives the theme's face and edge colours to pens 8, 9 and 0, so menus,
  dialogs and window furniture match; the pages keep a pure white pen.
  Under MultiTOS and MagiC the pens are given back while another program
  is in front.
- Documents can have **their own theme on 256-colour screens** too.
- **Colour pictures** come out in the right colours ((X)IMG palettes are
  by pen), and are fitted to the screen between events, a slice at a
  time, with a faster ditherer, instead of holding the screen.
- **FCOLOUR.CPX** (`extra/cpx`, in the package `EXTRA\CPX`): a Colour
  Setup CPX laid out like the Falcon's, with EdWord's themes in its
  title popup.
- **PC GEM:** XGDOS's outline fonts at any size; the theme colours GEM's
  own 3D look, menus and alerts; a printer GEM can't open no longer takes
  the screen driver down; EdWord's popups no longer hang.
- The About box: "(c) 2026 Francis C Bullen - MIT licence".

## New in 3.1.0
**PC GEM:**
- **Colour pictures on 16 and 256 colour screens** (the FreeGEM VGA and
  VESA drivers): pictures are dithered to the screen's own colours and drawn
  a strip at a time, in the memory layout each driver really uses. Works
  around three driver faults: red and blue swapped when colours are set,
  v_get_pixel answering the pen instead of the pixel, and copies narrower
  than 8 pixels running away (on the 256-colour drivers).
- The status line uses the system font at 12 points, like the menus.
- The toolbar icons are the right way round.
- The About box says EdWord is for Atari compatible computers and PC GEM.

**Atari:** the version number goes up with the PC GEM one; nothing else changes.

## New in 3.0.15 and 3.0.16
**Atari:**
- **Print preview is a view of the document** (File ▸ Print Preview, ^⇧P,
  or the toolbar's button), in the document's own window, with its own bar:
  back to the document, previous and next page, zoom, Print and PDF, and
  the page number. Edits made meanwhile show once you pause.
- **Split window** (View ▸ Split Window, ^⇧Y, or the toolbar): two panes,
  one above the other, each with its own scroll, in the page view, the split
  view or Quick Edit. Drag the bar between them by its grip; dragged to the
  top or the bottom the split goes. Click in a pane to work in it.
- **Ten clipboard slots**: Edit ▸ Cut to Slot, Copy to Slot and Paste from
  Slot (^⇧X, ^⇧C, ^⇧V) pop up the ten slots with the start of each. A slot
  holds text, a column block, or a picture or drawing. Tools ▸ Clipboard
  Slots… shows all ten in a document, one heading each; saving it writes
  them back. Tools ▸ Clear Clipboard Slots… empties them. The slots are files
  in the clipboard folder and last only while EdWord runs.
- **Bookmarks**: Insert ▸ Bookmark… (^⇧M) sets one of ten at the cursor,
  View ▸ Go to Bookmark… (^⇧B) goes to one; Alt+1–0 go to them and
  Alt+Shift+1–0 set them. Each shows as a small flag with the guides, is a
  `[Mark n]` code in the codes view, and is kept in RTF files (as a
  bookmark other programs read too).
- **Column (block) select**: drag with Alt held, or turn on Edit ▸ Column
  Select (^⇧K), to select a rectangle of text across lines; Cut, Copy, Paste,
  Delete and the slots work on it.
- **Find Previous** (Edit menu, Shift+F3 or ^⇧G); Find Next and Find Previous work
  with the Find window closed.
- **Clone** (File ▸ Clone): a copy of the document in a new window,
  named NewDoc01, NewDoc02…
- **Edited or Saved** shows in the status line, and *Printing n/m* while a
  document prints in the background.
- **Background printing** (Preferences ▸ Documents, when XGDOS is loaded):
  each print job goes to its own file and prints a band at a time while
  you carry on; a job keeps its own copy of the document.
- **Print resolution** (Preferences ▸ Documents): the printer's own, or at
  most 150, 300, 600 or 1200 dpi (faster, coarser drafts).
- **Dialogs and alerts are windows over their document**, and several can
  be open at once (each document's own); a document can't be closed while
  one of its dialogs is open.
- **EdWord's own file selector**, laid out like TOS 4's (drives A–U, U for
  MiNT), opens as a sheet on its document's window: it moves with the
  window, can be resized, and greys the document behind it until it is
  answered. With a file selector of its own installed (an `FSEL` cookie, or
  MagiC) the system's is used; Preferences ▸ Documents chooses.
- **Free memory** in the About box.
- **Faster cursor movement**: the menus are updated only where something
  changed, and a held cursor key's repeats are taken together.
- **Less memory**: the tool windows, charts, freehand drawing, colour
  picture lookup and progress bar take their memory only while they are in
  use, and the thesaurus only while its window is open.
- **Menus rearranged** to stay inside TOS's menu limits: page navigation and
  Go to Bookmark in the View menu, Repaginate, the clipboard slots and the
  colour theme in the Tools menu.

**EdWord Lite** (`EDWLITE.PRG`, `make LITE=1`): for a 1 MB ST, or a 4 MB one
with GDOS loaded. About 175 KB smaller in memory than EdWord, and the
spelling dictionary stays on disk and is read as it is needed (about 30 KB
in memory instead of 340 KB–1 MB). English is built in; the other languages
come from the `EDWORDxx.LNG` files, one at a time. It saves EdWord's own
files and reads RTF, 1st Word Plus, text and GEM IMG pictures. It has no
PDF export (print to XGDOS's PDF driver instead), no export, clipboard
slots, colour themes, file selector of its own, drawing window, bookmarks,
charts or split window; their menu items are greyed. Documents with
drawings, charts or bookmarks keep them when Lite saves. It keeps its
settings in `EDWLITE.INF` (from `EDWORD.INF` the first time).

**Amiga:** print preview as a view, split window, bookmarks (Control+1–0
go, Amiga+1–0 set), column select (Alt+drag), Find Previous, Clone, the ten
clipboard slots (files in `T:`, or `RAM:` without a `T:`) and Edited/Saved in
the title, as on the Atari. **EdWord13 now starts on Kickstart 1.2 and 1.3**:
it used exec's StackSwap, which only 2.0 has, and crashed at once (Guru
0000000B).

## New in 3.0
- **One Font menu** with the fonts and the point sizes together; Style menu
  for plain/bold/italic/underline and colour.
- **Spelling as you type** (Tools menu or Preferences): unknown words get a
  wavy underline; hold the left button on one for suggestions, Ignore All and
  Add to dictionary.
- **Find and Replace** in a non-modal window: match case, whole words,
  backwards, Replace, Replace All; F3 finds again.
- **Line spacing** single, 1.5 and double; **indents** and **hanging
  indents** (a tab in the first line moves to the indent).
- **Three views** per window: page view with styling, split view with the
  formatting codes, and full-window *Quick Edit* of the codes in the system
  font. Codes now cover spacing, indents, lists, headings, contents, tables
  and column breaks.
- **Thesaurus** (Shift+F7) from Open English WordNet: 31,000 headwords,
  meanings by part of speech, synonyms, base-form lookup, replace in place.
- **Window menu**: page/split/quick views, zoom, toolbar, tile side by side,
  tile stacked, cascade, iconify, send to back, next window, window list.
- **A View menu** with the views, zoom, toolbar, rulers and guides, so the
  Window menu is short enough for TOS 1-4: their AES saves the screen
  under a drop-down menu in a buffer a quarter of the screen's size and
  doesn't check it, and the long Window menu hung or crashed TOS 4 in 256
  colours. On TOS 1-4 the Font and Window menus list as many fonts and
  windows as that buffer allows (More fonts.../More windows... for the rest).
- **Zoom** 50-500 % in the page view (ST, PC GEM and Amiga; 50-200 % on Windows,
  50-300 % on the Mac), from the toolbar or F7/F8, and **Fit
  Page Width** (View menu, the toolbar's zoom popup, Shift+F8 on the ST):
  the page fills the window's width and follows it when the window changes
  size. On the ST, **Fit Whole Page** (View menu, the zoom popup) shows
  the whole page, its height too, down to 10 %.
- **Multi-level undo and redo** (100 steps; Undo key, Shift+Undo), covering
  text, formats, tables, page settings, pictures and drawings.
- **Bullet and numbered lists** (F9, F10).
- **Tables**: insert, Tab/Return navigation, wrapping cells, grid lines,
  table settings (rows, columns, column widths), insert/delete rows and
  columns, delete table.
- **Margins per document and per page** (this page, or this page onwards).
- **Multi-column pages**: 1-4 columns per page with a gap, column breaks.
- **Table of contents**: mark headings 1-3, insert and update the contents
  with dot leaders and page numbers.
- **Document summary**: pages, words, characters, paragraphs, lines, tables,
  pictures.
- **Version in the About box**, with the version and the sentence under it
  settable from make: `make ED_VERSION=3.1 ED_ABOUT="Built for our club"`.
- **Five languages** for the user interface and the manual: English, German,
  Spanish, Italian, French — and on the ST a sixth, **Czech** (menus,
  dialogs and spelling; no manual yet). The TOS language is used at first;
  Preferences changes it. The thesaurus stays British English.
- **Czech (ST)** needs a Czech system font: the Czech letters are those of
  the Kamenický code page in 0x80-0xAB, the rest of the Atari character set
  as it is. In Czech, documents use that character set (RTF and EWR files
  are written in Windows-1250 with the letters as Unicode too, so other
  programs read them right), dates can be written 27.10.2026 (the first
  choice in Czech), and the Czech dictionary is `EDWORDCS.DIC`.
- **Resource files (ST)**: the menu bar, every dialog (and the dialogs in
  the Find, Spelling, Thesaurus, Import and Export windows and the progress
  window), the font selector, the toolbar with its icons and the size,
  colour and zoom popups come from `EDWORD.RSC` (one file per language,
  `EDWORDDE.RSC` and so on), so they can be changed with a resource editor
  and are drawn and handled by the AES. EdWord needs the files beside it.
  With an AES that has 3D objects (TOS 4, MultiTOS, MagiC, XaAES, MyAES)
  they take the 3D look; under MagiC the check boxes, radio buttons and
  edit fields are MagiC's own. On 16 colours and more the toolbar's icons
  are in colour.
- **Colour themes (ST, 256 colours and more)**: Tools > Colour Theme... picks
  one of the Windows 95 schemes, under other names (Aubergine, Blush,
  Classic, Damson, Drizzle, Dune, Harvest, Lagoon, Lavender, Nautical, Pine,
  Shale, Squash, Sycamore, Tempest, Terracotta), or each of its six colours
  by hand. It colours EdWord's own furniture: the toolbars, the status line,
  the rulers, the quick codes and the desk around the pages. The dialogs,
  menus and window frames stay the AES's, and so do its colours (the
  theme's are pens 250-255); the pages are drawn as before.
  The dialog shows a small picture of a window in the theme, which follows
  each theme picked (Cancel puts the colours back).
- **Menus that TOS can drop down**: TOS 1-4 keep the screen under a menu in
  a buffer a quarter of the screen's size and don't check it, so
  tools/mkrsc.py refuses a menu too big for it in any language. The table's
  rows and columns are in Table Settings, the headings in the Style menu
  and Repaginate in the Tools menu.
- **Pictures placed to the pixel**: positions and sizes are kept in twips
  (1/20 point), so a picture or drawing lands on the screen pixel you drop
  it on at any zoom; Shift+arrow keys move a selected one by one pixel.
- **Drawings**: boxes, rounded boxes, ellipses, lines, triangles and
  freehand strokes in a drawing window, with fill, line width and colour; the text flows around the
  box or around the shapes themselves.
- **Pictures**: GEM IMG (mono, colour, XIMG, and true colour: 16, 24 and
  32 planes), PNG (every kind, interlaced too; transparent parts on white)
  and IFF ILBM/PBM (1-8 planes, EHB, HAM6/HAM8, 24-bit), including Atari ST
  IFF files from Deluxe Paint ST (its vertical VDAT compression and RAST
  palette changes) and colour maps that use only the ST's 3 or 4 bits a
  colour. Move, resize and flow text around them. On screens of 15 bits or
  more (Falcon high colour, NVDI/fVDI graphics cards) and on the Mac they
  show in full colour; on 4, 16 and 256-colour screens (ST medium, TT,
  Falcon) they are dithered to the screen's colours when there are 2 MB or
  more free, and shown in black and white on smaller machines. Colour PDFs
  carry them in full colour.
  Colours are kept in the RTF.
- **Charts** of a table's numbers: pie, bar, 3D pie and 3D bar, above,
  below, left or right of the table. Click the chart (or use Insert ▸
  Chart…; on the Mac also right-click the table) for a menu of the kind and
  place; on the Amiga a click opens a small dialog. The rows are the
  categories, the columns of numbers the series; a first row of words or
  years names the series and a first column of words the categories.
  Charts follow the numbers as you type, print, and go into the PDF.
- **Spelling in five languages** (six on the ST): German, Spanish, Italian,
  French and, on the ST, Czech dictionaries besides English (Preferences ▸
  More ▸ Dictionary on the ST, Preferences ▸ Dictionary elsewhere). The checker
  accepts German compound words made of two known words and French and
  Italian elided forms (l'homme, dell'anno), and suggests words with the
  language's accented letters.
- **Pictures on the clipboard**: on the ST, Copy or Cut on a selected
  picture or drawing writes `SCRAP.IMG` (24-plane true colour when the
  picture has its colours, as Papyrus reads it), and Paste inserts a
  `SCRAP.IMG` that is newer than the clipboard's text. On the Mac pictures
  go to and come from the clipboard as images, and on Windows as bitmaps
  (CF_DIB).
- Everything new is saved in RTF (standard RTF where there is one, EdWord's
  own groups otherwise) and appears in the print preview and the PDF.
- **EdWord documents (.EWR, ST)**: Save writes EdWord's own file, which is
  RTF with all of EdWord's groups and `{\*\edword N}`, the version of the
  format. Everything EdWord adds goes in a `{\*\ed…}` group that a reader
  skips if it doesn't know it, so an older EdWord opens a newer file (without
  what it doesn't know) and a newer one an older file, and other programs
  open an .EWR as RTF. Open shows .EWR files; an RTF or any other file opened
  is saved as an .EWR under a new name. **Export ▸ RTF** writes standard RTF
  for other programs (Word, TextEdit, LibreOffice): none of EdWord's groups,
  and the pictures as PNG pictures in the text, in the paragraph beside
  which they were (not placed on the page; drawings are left out).
- **File ▸ Import… and File ▸ Export…** each open a window that stays
  open while you work (a floating panel on the Mac). Choose the format —
  RTF, Text, Markdown, 1st Word Plus, Protext, or PDF for export; Automatic
  for import — and its options, then *Import…* or *Export…* asks for the
  file. Options that don't apply to the chosen format are greyed out.
  - Export writes a copy of the document used last, which the window names;
    the document keeps its own name. Text has line ends and character set;
    PDF (ST and Amiga) has the resolution.
  - Import has the character set and line handling for plain text, and
    opens the file in a new window or puts it into the current document at
    the cursor.
  - Open still reads every format, recognising each by its contents.
- **Protext** import and export (Arnor's word processor for the CPC, PCW,
  ST, Amiga and PC): bold, italic and underline; hard and soft returns;
  justified paragraphs (soft spaces); centred lines (`>CE`); the left
  margin from the ruler; line spacing (`>LS`); headers and footers with
  the page number (`>HE`/`>FO` with `%`); and page breaks (`>PA`). Other
  stored commands and comments are skipped. A CPC file's AMSDOS header is
  recognised. Export uses the extension `.PRO`.
- **Markdown** import and export (`.md`): headings, bold/italic, lists,
  quotes, code blocks, pipe tables, rules and links come in as EdWord
  formatting; export writes the same back. Open and Import detect it.
- **1st Word Plus** import and export (`.DOC`): bold, italic and underline,
  the ruler (paragraph width and justification), headers, footers, page
  breaks, stretch spaces and soft line ends.
- **Printing** from the print preview's new Print button (and File ▸ Print):
  page range and copies. On the ST it prints through the GDOS printer driver
  (device 21), about eight times faster than before, with a Cancel button in
  the progress window (or Esc/Undo), the busy bee only over EdWord's
  windows, and in colour on a GDOS colour printer driver (8 pens or more):
  the Print dialog chooses Colour or Black and white, and colour pictures
  print in colour too, dithered to six inks and black (pure inks in pens of
  their own with 16 pens or more); on the Mac through the standard print dialog; on the Amiga
  through `printer.device` with the Preferences printer; on Windows through
  the Windows Print dialog.
- **Page navigation**: Previous page, Next page and Go to page… in the View
  menu (Amiga and Windows: Edit menu), with keys on every platform.
- **Repaginate** (ST: Tools menu, F2; Amiga and Windows: Edit menu; Mac: View menu, ⌥⌘R) lays every page out
  again and brings the table of contents' page numbers up to date.
- **Page breaks**: Insert ▸ Page Break, Control+Return (Ctrl+Enter on
  Windows, ⌘Return on the Mac) and a new toolbar button; Control+Shift+Return
  breaks to the next column.
- **Page numbers** (Insert ▸ Page Numbers…): top or bottom of the page, left,
  centre or right, as `1`, `Page 1`, `Page 1 of 3` or `- 1 -` (in the
  interface language), on the first page or not; Remove takes it away. It
  fills in the header or footer, which Header and Footer can still edit.
- **Printing a page range** (ST and Amiga): all pages, the current page, from
  … to …, or a list such as `1-3, 5, 8-`, and the number of copies. Windows
  and the Mac use their own Print dialogs, which have pages and copies.
- **Paragraphs kept whole across pages** (ST): no widows or orphans (a lone
  first or last line of a paragraph on a page), headings kept with the text
  under them, and short paragraphs moved whole to the next page. Preferences
  ▸ More… chooses: Anywhere, No widows/orphans or Keep paragraphs together
  (the default).
- **Blinking caret** (ST): the text cursor flashes on and off (XOR), and stays
  on while you type or click.
- **Busy bee only over EdWord** (ST): during long work the pointer is the bee
  over EdWord's windows and the arrow anywhere else.
- **New from Template…** (ST, File menu): a UK letter (A4, your address and
  the date on the right), a US block-style letter (US Letter) or a newsletter
  (big title, issue and date, contents, then two columns from page 2 with
  page numbers). Your name and address are remembered for next time.
- **Untouched Untitled window closes** (ST) when you open a document or make
  one from a template, as long as nothing was typed in it.
- **Documents folder** (ST, Preferences ▸ More…): where the file selector
  starts; `C:\DATA\DOCPROC\EDWORD` at first, made if it isn't there (and
  only on a drive the machine has).
- **Unicode text and Markdown**: import and export as UTF-8 or UTF-16 (with a
  byte order mark, read in either byte order); characters the ST can't show
  become the nearest ones it can.
- **Rulers and guides**: rulers along the top and left of the page view and
  dotted margin/column guides on the page, each switched on and off from the
  toolbar or the menu (remembered in Preferences). Double-click a ruler for
  Indents (top) or Page layout (left).
- **ST: dialogs and progress bars in windows.** Every dialog and gauge is a
  movable window over its document, titled with the document's name;
  Undo/Esc cancels, Alternate + the underlined letter picks a button.
  Several can be open at once (up to four), alerts too. If the AES has no
  free window, the old modal dialog is used.
- **Progress bars (ST, Amiga and Windows)** for opening, importing, saving and
  exporting documents, loading pictures and loading a dictionary. The bar
  only appears when the job takes more than a third of a second.
- **ST: window positions are remembered** for the session: a document,
  dialog or tool window reopens where it was last closed.
- **ST: 3D dialogs.** Under an AES with 3D objects (TOS 4, MagiC, XaAES,
  N.AES, MyAES) dialogs use the 3D flags, and MagiC's object extensions
  (`WHITEBAK` check boxes and round radio buttons, underlined shortcut
  letters) where `appl_getinfo(13)` reports them.
- **ST: font selector** shows any number of fonts (scroll bar, Home, type a
  letter to jump). It is an AES object tree: its buttons, arrows, scroll bar
  and check boxes are the AES's own, with its look and its feedback.
- **ST: popup menus** (the toolbar's font, size, colour and zoom lists, the
  chart menu) are the AES's own `menu_popup` when the AES has one (AES 4,
  MagiC, XaAES, MyAES, N.AES): its look, keyboard navigation and scrolling.
  Older AESes get EdWord's own popup.
- **ST: faster scrolling**: when the window is on top and nothing covers
  it, scrolling moves what is on screen with `vro_cpyfm` and draws only the
  strip that comes into view (sliders, arrows, cursor keys, dragging a
  selection). If the `FONTSELECT` environment variable names a running
  font selector, EdWord uses it through the font protocol (`FONT_SELECT` /
  `FONT_CHANGED`).
- **ST: PDF export under memory protection** (MiNT/XaAES, NVDI) no longer
  crashes: bitmap font data is read in supervisor mode.
- **Up to 32 documents** open at once (the AES window limit is respected);
  the Window menu lists as many as fit and More windows… lists the rest.

### Menus and keys follow each platform
**Atari ST** (Atari's GEM conventions): the first menu is *EdWord*.
| Key | Command | Key | Command |
|---|---|---|---|
| ^N / ^O | New / Open | ^U | Close window |
| ^S / ^⇧S | Save / Save as | ^W | Next window |
| ^P / ^⇧P | Print / Print preview | ^Q | Quit |
| ⇧F3 or ^⇧G | Find previous | ^⇧Y | Split window |
| ^⇧K | Column select | | |
| ^⇧X / ^⇧C / ^⇧V | Cut / Copy / Paste with a slot | ^⇧M / ^⇧B | Set / Go to bookmark |
| Alt+1–0 | Go to bookmark | Alt+⇧1–0 | Set bookmark |
| ^F | Find and Replace | ^G or F3 | Find again |
| ^↑ / ^↓ | Previous / Next page | ^J | Go to page |
| ^B / ^I / ^⇧U | Bold / Italic / Underline | ^⇧F | Font selector |
| ^L / ^E / ^R / ^⇧J | Left / Centre / Right / Justify | ^⇧R | Rulers |

Changed from earlier versions: Close was ^W, Next window ^Tab, Find ^G,
Justify ^J, Underline ^U, Print preview ^P.

**Amiga** (Amiga User Interface Style Guide): the first menu is *Project*
with Right Amiga N, O, S, A (Save As), P (Print), W (Close), ? (About) and
Q, plus *EdWord Help...*; Edit has Z, Y, X, C, V, F (Find) and G (Find again).
The last menu is the style guide's *Settings*: *Create Icons?*, *Preferences...*
and *Colour Theme...*. Requesters have the positive choice (OK) at the
bottom left and Cancel at the bottom right. Two clicks select a word, three
the line, four put the cursor back; the text cursor flashes. Cursor keys: Shift
goes to the line's ends or a windowful up/down, Alt by words and by pages,
Ctrl to the document's ends, and **Shift + Alt extends the selection**
(it was Shift before).

**Windows** (the usual Windows keys): File, Edit, Insert, Font, Style,
Paragraph, Tools, Window and Help, with Ctrl N, O, S, Shift+S (Save As),
P, W (Close), Z, Y, X, C, V, A (Select All), F (Find), F3 (Find again),
G (Go to page), B, I, U, L, E, R, J, T (Font selector), K (Spelling),
Ctrl + / Ctrl − (zoom) and Alt+F4 (Exit). Cursor keys: Home/End, Page Up/
Down, Ctrl by words and to the document's ends, Ctrl + Page Up/Down by
pages, and **Shift extends the selection**. The right mouse button opens
a menu: spelling suggestions on a misspelt word, Cut/Copy/Paste/Select
All on text, Properties/Delete on a picture or drawing.

**macOS** (Apple's Human Interface Guidelines): EdWord, File (Import… ⇧⌘I,
Export… ⇧⌘E), Edit, Insert, Format (Font, Colour and Text submenus),
View, Tools, Window and Help (which opens the manual). View has Rulers ⌘R,
Guides, zoom, Previous/Next page ⌥⌘↑/⌥⌘↓ and Go to Page ⌥⌘G.

## Start-up log and safe start
Built with `make EDLOG=1`, EdWord writes `EDWORD.LOG` next to the program each
time it starts. A normal `make` leaves the logging out. The log covers:
- the AES version and the VDI workstation it opened;
- which GDOS was found, with the FSMC cookie for Speedo;
- every font-loading step and each font's name, id and outline flag;
- the first metric calculations for each font;
- the first text drawn;
- every step of a PDF export: the gauge, each band of each page, each
  line drawn, and for each new character the VDI outline call (before and
  after) or the bitmap font it came from, with the Line-A font list. Exporting
  allows another 4,000 lines of log, so start EdWord, export straight away,
  and send `EDWORD.LOG`. If EdWord crashes, the last line shows the step it
  was on.

Each line is written and the file closed again, so if EdWord stops the last
line shows how far it got.

Hold **Control** while EdWord starts to skip loading GDOS fonts entirely; it
then runs with the system font only. Hold **Alternate** to size outline
fonts with `vst_point` instead of `vst_arbpt`.

When EdWord measures a font for the first time, the log lists every VDI call
(`vst_font`, `vst_arbpt`, `vst_effects`, the width queries, `vqt_fontinfo`)
before and after it is made.

## SpeedoGDOS
With GDOS present, EdWord opens its screen workstation as device `Getrez()+2`,
as GDOS expects, rather than device 1. EdWord detects SpeedoGDOS/FSMGDOS (`vq_vgdos() == '_FSM'`). It then:
- reserves the scratch buffer (`vst_scratch`) before loading fonts;
- reports font errors to EdWord rather than writing them on the screen (`vst_error`);
- selects the Atari character map (`vst_charmap`), so accented letters print correctly;
- sizes outline fonts with `vst_arbpt`, so any point size works (Size ▸ Other…, 4 to 150 points;
  the font selector lists sizes up to 150);
- measures outline fonts with `vqt_advance`, SpeedoGDOS's own width call;
- makes the `vqt_fontinfo` call itself, with full-size reply buffers. gemlib's binding has room
  for only the standard 2 + 10 words, and SpeedoGDOS returns more, which crashed EdWord 2.2;
- runs with a 64 KB stack;
- draws text word by word at its laid-out position, so outline-font rounding never builds up along a line.

## EdWord for macOS (`mac/`)
A Cocoa version built on the same core, so documents, layout, RTF, PDF,
spelling and the thesaurus behave exactly as on the ST.
```
cd mac && make               # EdWord.app (Apple silicon and Intel)
make dmg                     # EdWord.dmg to hand out
```
Needs macOS 11 or later, the Xcode command line tools and python3. The
dictionary and thesaurus are copied into the app bundle. Fonts are the Mac's
own (any installed font, any size); printing uses the standard Mac print
dialog, which also offers Save as PDF.

## EdWord for the Amiga (`amiga/`)
Two programs from the same source, on any 68000 or better:

- **EdWord** for AmigaOS 2.04 (V37) or newer: GadTools menus and gadgets,
  ASL requesters, diskfont fonts.
- **EdWord13** for Workbench 1.2 and 1.3 (Kickstart 33/34). It has all of
  EdWord's features; what 1.3 lacks (GadTools, asl.library, tag calls,
  public screens, EasyRequest) is done by `amiga/ami13.c`, with its own
  gadgets, menus, requesters and a file requester (Volumes, Parent, a
  pattern such as `#?.(rtf|txt)`). It needs 1 MB of memory or more, plus
  room for a dictionary if spelling is used.

**The screen:** by default EdWord opens its own high-resolution interlaced
screen (640 × 512 on PAL, 640 × 400 on NTSC; the flicker-fixed DblPAL or
DblNTSC mode instead on AGA when the Workbench uses it) with 32 colours; its
dialogs, gadgets and toolbars are laid out for it (square pixels).
*Preferences* > *Screen* chooses instead: *High res* (not interlaced);
*Like the Workbench* (the Workbench's own mode, size and colours, a graphics
card's high or true colour included); *Other mode...* (the screen mode
requester: any mode and size, 4 to 256 colours, or 15, 16 or 24 bits on a
graphics card; asl.library 38, Workbench 2.1, so not on 1.3); or *Workbench
screen*, where the documents open as windows on the Workbench. *Colours*
sets 16, 32, 64, 128 or 256 colours for EdWord's own screen (256 needs AGA;
with fewer the chipset can't show, EdWord opens with as many as it can), or,
with a graphics card, high colour (16 bit) or true colour (24 bit), in a
mode of the card's at the Workbench's size. A new screen mode takes effect
at once: EdWord closes its screen and opens the new one, with the documents
laid out again in their windows. On the Workbench screen
EdWord's colours are the nearest the Workbench has (on 3.0 and newer it asks
for its own pens), and closing the last document quits EdWord. The mouse
pointer is the Workbench's, at its resolution (a high-resolution pointer
stays one on EdWord's screen); on Workbench 3 and newer the busy pointer is
the one chosen in the Pointer preferences.

**Graphics cards (RTG):** with Picasso96 (or CyberGraphX), EdWord's screen
can be any of the card's modes, high and true colour too. EdWord draws with
the same pens there, and pictures in their own colours (Picasso96API.library,
or cybergraphics.library).

**Colour themes:** *Settings* > *Colour Theme...* picks one of 17 themes, with a picture of
the theme in the dialog,
(Amiga, the usual colours, and the Windows 95 schemes of the Atari version),
seen at once. On EdWord's own screen of 32 colours or more a theme colours
the windows, menus, title bars and gadgets as well as EdWord's toolbars,
rulers and the desk around the pages; on the Workbench screen (32 colours or
more), only EdWord's own toolbars, rulers and desk. With 256 colours or fewer
one theme is for all documents; on a graphics card's screen of 16 bits or
more each document can have its own (*This document* or *All documents*):
its colours go into the pens while EdWord draws in its window, the active
document's theme colours the screen's title bar and the active window's
title bar, and inactive windows' frames keep the theme for all. The codes
view (Quick Edit and the split view's lower half) is in the theme's colours. The toolbar's icons are in colour on
screens of 16 colours or more.

**Fonts:** any Amiga font in `FONTS:` (bitmap fonts are scaled to sizes they
don't have), and the **Speedo outline fonts** in the `Speedo` drawer next to
EdWord (and in `SPEEDO:` if it is assigned): the eight Bitstream fonts XGDOS
has come with EdWord (Charter and Courier 10 Pitch, each in four styles), and
any other `.SPD` font, SpeedoGDOS's too, can be added. EdWord draws them
itself with XGDOS's Speedo decoder and scan converter (`amiga/spd/`), hinted
to the pixel grid and at the screen's pixel shape: characters are made and
kept in fast memory, a run of text is put together there and drawn with one
blit through a little chip memory. On a graphics card's screen and on
EdWord's own 256-colour screen the text is smoothed: characters are made at
four times the size and each pixel's coverage blended with the screen (up
to 240 pixels high; bigger text is sharp as it is). PDFs and printing use the outlines at the
printer's or PDF's resolution. Amiga fonts are scaled to at most 180 pixels
high (120 with 3 to 8 MB free when EdWord starts, 72 with less, as diskfont
scales a whole font at once); bigger text enlarges those.

**Pictures:** IFF ILBM, PNG and GEM IMG, and on Workbench 3 and newer any
format a picture datatype is installed for (GIF, JPEG, BMP...). They show in
colour on screens of 8 colours or more (dithered to the screen's colours;
EdWord's 256-colour screen keeps a colour cube for them) and in true colour
on a graphics card, when there are 2 MB or more of memory to spare.

**Icons:** `amiga/EdWord.info` and `amiga/EdWord13.info` are the programs'
icons; `amiga/EdWordDoc.info` is a document icon that opens with EdWord.
With *Settings* > *Create Icons?* (also in *Preferences*, on by default)
each document saved without an icon gets a copy of it, its default tool
EdWord's own path (Workbench 2 and newer). They are in the format every
Workbench reads, from 1.2 on. `make icons` makes them again
(`tools/mkinfo.py`).

**Installing:** copy `amiga/EdWord` (or `EdWord13`) and its `.info`,
`amiga/EdWordDoc.info`, `amiga/EdWord.guide`, the `amiga/Speedo` drawer, and `dict/EDWORD.DIC` and `dict/EDWORD.THS` into one
drawer. Preferences are kept in `EdWord.prefs` in the same drawer; add
`dict/EDWORD??.DIC` for spelling in the other languages.

**Documents** are saved as EdWord documents (`.ewr`, RTF with EdWord's own
group, as on the Atari); *Export* writes standard RTF for other programs.

**Keys:** the menu shortcuts are Right Amiga + letter (see *Menus and keys*
above); F3–F10 as on the ST; Ctrl + Return inserts a page break; Esc closes
a dialog; Help opens `EdWord.guide` (AmigaGuide) in MultiView, or AmigaGuide
on 2.x, on EdWord's screen.

**Public screen and ARexx** (Workbench 2 and newer): EdWord's own screen is
a public screen named `EDWORD.1` (`EDWORD.2` for a second EdWord), so other
programs can open on it; EdWord asks for their windows to be closed before
it closes or changes its screen. Its ARexx port has the same name, with the
style guide's commands (NEW, OPEN, SAVE, SAVEAS, CLOSE, PRINT, QUIT [FORCE],
CUT, COPY, PASTE, ERASE, UNDO, REDO, SELECTALL, FIND, FINDNEXT, HELP, ABOUT,
ACTIVATE, DEACTIVATE) and EdWord's own (TEXT, NEWLINE, GOTOPAGE, PREVPAGE,
NEXTPAGE, PDF, and FILENAME, VERSION and PUBSCREEN, which return results).
`EdWord.guide` lists them, for example:
`rx "ADDRESS EDWORD.1; NEW; TEXT 'Hello'; NEWLINE"`.

**Building** (with Bartman's m68k-amiga-elf GCC from the vscode-amiga-debug
extension, which brings the NDK headers and elf2hunk):
```
export PATH=<toolchain>/bin/linux/opt/bin:<toolchain>/bin/linux:$PATH
cd amiga && make             # EdWord
make AMI13=1                 # EdWord13, for Workbench 1.2/1.3
make icons                   # the .info files
make EDLOG=1                 # ... writing timings to EdWord.log
```
No C library is needed: `amiga/sys` holds the start-up code and the small
libc EdWord uses (with the 64-bit multiply and divide GCC calls). Large local
variables are kept static, as GCC 15 for the 68000 mis-addresses stack
frames over 16 KB. The version shown is the one in `gemui.h`. The Speedo
code in `amiga/spd/` comes from XGDOS and is dual-licensed: GPL version 2
or, in EdWord, EdWord's MIT licence (see `amiga/spd/README.TXT`).

## EdWord for Windows (`win/`)
One 32-bit program, `win/EdWord.exe`, for **Windows 95 to Windows 11**
(also NT 4, 98, Me, 2000, XP, Vista, 7, 8 and 10; and Wine). It needs no
run-time library (not even msvcrt.dll): only the Windows API that every
version has, so the same file runs on all of them. 4 MB of memory is
enough, plus room for a dictionary.

- **Windows:** a frame window with the menus holds the documents (MDI):
  maximise one, tile or cascade them, minimise them. Find and Replace,
  Spelling, the Thesaurus, Import, Export, the font selector, print
  preview and the drawing window float above it.
- **Fonts:** every TrueType font installed. EdWord starts with Courier
  New, Arial and Times New Roman, then the rest in alphabetical order.
  Text is drawn at the positions the layout gives it, so the screen, the
  printout and the PDF match.
- **Printing** uses the Windows Print dialog (any printer, the pages,
  the copies) and prints at the printer's own resolution; *Export PDF*
  makes a PDF without any printer.
- **Clipboard:** Copy puts the text on the clipboard as Rich Text Format
  (other word processors paste it with its fonts and styles) and as plain
  text; a selected picture or drawing goes as a bitmap. Paste takes RTF,
  text or a bitmap (a picture) from other programs.
- **Files** can be dropped on the window from Explorer, or named on the
  command line (`EdWord.exe letter.rtf`).
- **Settings** are kept in `EdWord.ini` in `Application Data\EdWord` (on
  Windows 95, next to the program), with personal dictionaries and the
  auto-save copies of untitled documents.

**Installing:** copy `win/EdWord.exe`, `dict/EDWORD.DIC` and
`dict/EDWORD.THS` into one folder (for example `C:\Program Files\EdWord`),
with `dict/EDWORD??.DIC` for spelling in the other languages, and make a
shortcut to `EdWord.exe`. The user interface follows the Windows language
(English, German, Spanish, Italian or French) until another is chosen in
*Preferences*.

**Building** with clang and lld as a cross compiler (any platform) and the
mingw-w64 headers and import libraries:
```
cd win && make               # EdWord.exe
make W32INC=<mingw>/include W32LIB=<mingw>/lib     # if they are elsewhere
make EDLOG=1                 # ... writing timings to EdWord.log
make icon                    # win/res/edword.ico (from mac/icon.py; Pillow)
```
`win/sys` holds the start-up code and the small C library EdWord uses, on
the Windows API (memory from HeapAlloc, files on CreateFile).

## EdWord for PC GEM (`pcgem/`)
EdWord for **FreeGEM and OpenGEM on DOS**: the Atari front end and core,
compiled unchanged as a 32-bit DJGPP program, `pcgem/EDWORD.APP`. It needs
a 386 or later, a 640-pixel-wide GEM screen and a DPMI host (CWSDPMI.EXE
beside it or on the PATH). It reads the Atari resource files, dictionaries
and thesaurus, so it has the same menus, dialogs and languages. With
[XGDOS for PC GEM](https://github.com/FrankBRetro/xgdos) (started from
GEM.BAT as `XGDOS GEMVDI`) it has Speedo outline fonts at any size;
without it, GEM's bitmap fonts. `pcgem/README.TXT` is the user's guide and
lists what isn't done yet.

`pcgem/include` holds GEMLib-style `gem.h`, `vdi.h` and `osbind.h`. They
are implemented by `pgaes.c` and `pgvdi.c` on John Elliott's GEM bindings
for DJGPP (which run the 16-bit GEM from protected mode), `pgrsc.c` (reads
the Atari `.RSC` files) and `pgtos.c` (the TOS calls EdWord makes, on DOS).
The front end has a few `#ifdef PCGEM`s, mostly to keep drop-down menus
within the size the PC AES can save the screen under. Fbench for PC GEM
uses the same layer.

```
source ~/work/vibe/PC-GEM/scripts/djgppenv.sh   # DJGPP gcc and the GEM bindings
make -C pcgem                 # pcgem/EDWORD.APP  (EDLOG=1: start-up log)
make -C pcgem dist            # pcgem/EDWORD-<version>-PCGEM.zip
```
The build and test set-up for the Mac (DJGPP, Open Watcom, the bindings,
DOSBox-X and OpenGEM) is in the PC-GEM project.

## Building
```
make                         # every processor's version, then DIST: DIST/EDWORD ready
                             #   to copy to an Atari, DIST/CPU/<cpu> the faster
                             #   programs, DIST/LANG/<lang> each language's dictionary
                             #   and manual; and all of it in EDWORD-<version>.zip
make EDWORD.PRG              # just the 68000 version
make EDLOG=1                 # ... with the start-up log (EDWLOG.PRG in the package)
make ED_VERSION=3.1 ED_ABOUT="Built for our club"
                             # version number and About-box sentence
make EDDEMO=1                # ... that runs DEMO.SCR (manual screenshots)
make EDTEST=1                # EDWTEST.PRG, the test build (in DIST/TEST too): in
                             #   English it runs every enabled menu command, types
                             #   and edits in the page view, the split view and
                             #   quick edit, makes a table, copies and pastes,
                             #   saves an .EWR, exports every format, closes and
                             #   loads them back, checking as it goes; the log is
                             #   EDTEST.LOG (pass/FAIL lines, a count, DONE), its
                             #   files go in EDTEST\; TEST.SCR beside it replaces
                             #   the built-in script (demo.c lists the commands)
make CPU=030                 # EDW030.PRG; also CPU=030F, CPU=040, CPU=CF
make cpus                    # all four (objects in build/<cpu>)
make rsc                     # EDWORD*.RSC and edrsc.h from lang/strings.txt
                             #   (tools/mkrsc.py; needs Python 3)
make MKDIC.TTP               # dictionary builder for the ST
make hosttest                # PC: tests the portable core (layout, codes,
./hosttest test/sample.rtf /tmp dict/EDWORD.DIC dict/EDWORD.THS
                             #   RTF, text, tables, undo, PDF, thesaurus...)
```
The 68k versions link with the usual 68000 C library, so its start-up runs
on any machine and `cpucheck.c` (compiled for the 68000 in every build) gets
to check the processor; `EDWCF.PRG` needs MiNTLib and gemlib built for
ColdFire (`m5475`, MiNTLib's `WITH_V4E_LIB=yes`).

`lang.c` and `lang.h` are made from `lang/strings.txt` by
`tools/mklang.py` (Python 3), which also checks that alerts, buttons and
the menu bar fit. To add a language, add its lines to `strings.txt` and its
code to `LANGS` in `mklang.py`.

To use another word list, run `make mkdic` and then
`./mkdic words.txt dict/EDWORD.DIC`. The other languages' word lists are
made from hunspell dictionaries and wordfreq frequency lists with
`tools/mkhun.py` (see `dict/COPYING.DIC`). `test/mkpics.py` makes the test
pictures hosttest reads. The thesaurus is rebuilt from the Open
English WordNet YAML sources with `tools/mkthes.py`.

The manuals are made by `manual/build.sh`: it builds the demo version, runs
`manual/demo.scr` in Hatari on a Falcon with TOS 4.04 in 640x400 with 256
colours, with EdWord set to each language in turn, to take the screenshots
(saved with their palette), and typesets `manual/src/*.txt` with ReportLab
(`manual/mkmanual.py`):
`HATARI=… TOS4=…/tos404.img sh manual/build.sh` (`LANGS="en de"` for some).

## Files
| File | Purpose |
|---|---|
| `gem.c` | start-up, preferences, menus, commands, keys, event loop |
| `cpucheck.c` | the processor check of the faster versions (68000 code) |
| `gemwin.c` | document windows: views, zoom, toolbar, page and codes panes, editing, tiling |
| `gemdlg.c` | the self-laying-out dialog builder, popups, alerts and all dialogs |
| `gemtwin.c` | Find and Replace, Spelling and Thesaurus windows; the spelling popup |
| `gemobj.c` | pictures and drawings: selecting, moving, resizing, the drawing window |
| `gemtool.c` | font selector window; the print preview view |
| `gemfsel.c` | EdWord's own file selector (a sheet on its document's window) |
| `gemtheme.c` | colour themes for the toolbars, status line, rulers and desk |
| `gemclip.c` | GEM clipboard, the ten clipboard slots, Insert > File, auto-save |
| `gemrend.c` | GDOS/Speedo fonts, metrics, page drawing, PDF glyphs |
| `tools/icons.h` | toolbar icons (made into EDWORD*.RSC by mkrsc.py) |
| `demo.c` | the screenshot script (EDDEMO builds only) and the test build's runner (EDTEST) |
| `doc.c` | text model, paragraph formats, tables, page formats, objects |
| `layout.c` | lines, pages, columns, tables, text flow around objects, hit testing |
| `edit.c` | selection, typing, styles, clipboard, table editing |
| `undo.c` | multi-level undo and redo |
| `docops.c` | table of contents, find and replace, statistics |
| `codes.c` | formatting codes view: build, parse, wrap |
| `rtf.c`, `text.c`, `pdf.c` | file formats |
| `md.c`, `fwp.c` | Markdown and 1st Word Plus |
| `protext.c` | Protext; also finding a file's format, and reading or writing any format |
| `prt.c` | printing: renders pages in bands at printer resolution |
| `pagedraw.c`, `raster.c` | PDF page rendering, shapes |
| `img.c` | pictures: GEM IMG, PNG (with its own inflate), IFF; colours, dithering, IMG writing |
| `chart.c` | charts of a table's numbers (whole-number maths) |
| `spell.c`, `thes.c` | spelling checker, thesaurus |
| `charset.c` | ST / Windows-1252 / Unicode, letter case, colours |
| `lang/strings.txt` | every user interface string in six languages (made into `lang.c`, and `EDWORDxx.LNG` for EdWord Lite) |
| `tools/` | `mkdic.c`, `mkthes.py`, `mklang.py` |
| `manual/` | manual sources, screenshots, builder, demo script and files |
| `mac/` | macOS version (Cocoa) |
| `amiga/` | Amiga versions (Intuition, GadTools; `ami13.c` for Workbench 1.3) |
| `win/` | Windows version (Win32 API and GDI, Windows 95 to 11) |
| `dict/` | `EDWORD.DIC`, `EDWORD.THS` and their licences |
| `LICENSE` | the MIT licence |

## Limits
- 32 documents at once (fewer if the AES runs out of windows); 255 fonts;
  255 paragraph formats, 48 tables, 64 pictures and
  drawings per document (32 in EdWord Lite and on Workbench 1.3); 12 columns per table, 16 shapes per drawing, 4 text
  columns per page.
- A PDF with searchable text uses the standard PDF fonts, so a GDOS font
  unlike Helvetica, Times or Courier (a script, say) looks different there;
  turn *Searchable* off to have it exactly as on screen. Accented letters
  outside Windows code page 1252 (Czech) lose their accents in such PDFs.
- The PDF resolution (screen, 150 to 1200 dpi) is that of the pictures, and
  of the whole page when the text isn't searchable. Bitmap fonts in such a
  PDF use the nearest size GDOS has loaded, as on screen.
- Zooming with bitmap fonts uses the nearest size that fits; outline fonts
  zoom exactly.
- Headers and footers in RTF files from other programs are not imported.
- 1st Word Plus pictures and footnotes are not imported; Markdown keeps
  only what Markdown can express (no fonts, sizes, colours or page layout).
- Protext uses the bytes of some accented letters (such as ä, é, ü) for
  its own codes, so EdWord writes those letters without their accents.
  Protext has no total page count, so a header's "of {pages}" is dropped.
  The Protext format was built from Arnor's published description and the
  manual, not tested against files from Protext itself.
- Charts read up to 24 rows and 6 columns of numbers. Their size is
  automatic. Black-and-white screens and PDFs tell the series apart by
  patterns.
- Pictures keep their colours only on screens of 15 bits or more on the ST
  (and on the Amiga with plenty of memory); a colour picture saved on such
  a machine still opens, dithered, everywhere else. EmuTOS doesn't answer
  `vq_scrninfo`, so there only the Falcon's own high-colour mode is used.
- The Amiga clipboard takes text only (no pictures yet); the clipboard
  slots take pictures.

## Licence
EdWord is free software under the MIT licence: Copyright (c) 2026 Francis C
Bullen. See `LICENSE` for the full text. Every source file carries a short
copyright line with `SPDX-License-Identifier: MIT`.

The word lists and the thesaurus in `dict/` are made from other projects and
keep their own licences (SCOWL; the German, Spanish, French, Italian and
Czech hunspell dictionaries under GPL, LGPL or MPL; Open English WordNet under
CC BY 4.0). They are separate data files EdWord reads at run time, listed in
`LICENSE` and given in full in `dict/COPYING.DIC` and `dict/COPYING.THS`.

The PC GEM program (`pcgem/EDWORD.APP`) is linked with John Elliott's GEM
bindings for DJGPP, based on Digital Research's GEM Programmer's Toolkit
and under the GNU GPL version 2, so that binary as a whole is passed on
under the GPL version 2; EdWord's own source stays MIT.
