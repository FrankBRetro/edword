# EdWord for SpriNTtoMac: the manual

**This version is experimental.** It has the word processor of EdWord 3.5 and a new interface, made with SpIDE. It has been tested on the simulator of the
[spasm](https://github.com/FrankBRetro/spasm) project, but hardly yet on SpriNTtoMac itself; printing and GDOS fonts have not been tried. Keep copies of documents that matter. The EdWord
you know is still there, one folder up, with its own manual, and both read and write the same documents.

*The pictures are from the simulator, which has only one font.*

- [Starting](#starting)
- [The window](#the-window)
- [Files](#files)
- [Editing](#editing)
- [Text, paragraphs and pages](#text-paragraphs-and-pages)
- [Tables and charts](#tables-and-charts)
- [Pictures and drawings](#pictures-and-drawings)
- [Tools](#tools)
- [Keys](#keys)
- [Scripts](#scripts)
- [What is different from the other EdWord](#what-is-different-from-the-other-edword)
- [Limits](#limits)

## Starting

The programs are in `C:\APPS\EDWORD\SPIDE`: `EDWRD030.PRG` for SpriNTtoMac and other machines with a 68030 or better, `EDWORD.PRG` for a 68000. Start one by a double click, or drop a
document on it.

The dictionaries belong beside the program: `EDWORD.DIC` (English), `EDWORDDE.DIC`, `EDWORDES.DIC`, `EDWORDIT.DIC`, `EDWORDFR.DIC` and `EDWORDCS.DIC`, and `EDWORD.THS`, the thesaurus. They are the
files of the other EdWord. If one is missing there, the folder above is looked at. It needs no resource file. Without a GDOS it says so, and has the system's font only.

It writes `SETTINGS.INF` (your preferences) and `EDWORD.INF` (where its windows were) into its folder. Those of the other EdWord are left alone. Your own words go to the `USER.UDC` that is
there already, and to a new one beside the program if there is none.

## The window

![A document](docs/document.png)

Each document has a window of its own. From top to bottom:

- **The first bar**: new, open, save, print, print preview, PDF; undo, redo; cut, copy, paste; find and replace, spelling; insert a table, new page; text and codes, two panes, rulers, guides.
  Rest the mouse on a button and a label says what it is (*Window > Show hints*). What is on looks pressed. If the window is too narrow for a bar, the bar has two arrows at its right end.
- **The lists**: the paragraph's style, the font, the size, the zoom. *Other...* in the list of sizes takes any size from 4 to 150 points. The zoom goes from 50 to 500 per cent; *Width* and *Page*
  fit the page to the window, and follow when you change the window's size.
- **The second bar**: bold, italic, underlined; left, centred, right, both sides; bullets, numbers.
- **The pages.**
- **The status line**: whether the text is edited or saved, the font, size and style at the cursor, the paragraph, the page and the zoom.

*Window > Theme...* gives the whole window other colours and looks, the rulers and what is around the pages included. On SpriNTtoMac it can follow the theme of the title bars, and be
see-through.

### The views

The *View* menu shows the same text in several ways:

| | |
|---|---|
| *Document* (F4) | the pages |
| *Document and codes* (Control Y, F5) | the pages, and below them the text with its codes. Both can be edited; a click goes from one to the other |
| *Codes* (F6) | only the text with its codes |
| *Two panes* | two places of the same document, one above the other. Drag the bar between them; at the top or bottom it ends the split |
| *Rulers*, *Guides* | rulers in centimetres; dotted lines for margins and columns, which are not printed |
| *File > Print preview* | the pages as they will be printed. The left and right cursor keys change the page, Space or a click zooms, Esc goes back |

![Text and codes](docs/codes.png)

Codes are written in square brackets, and each holds until the next one of its kind: `[Font name]`, `[Size 12]`, `[B]` `[/B]`, `[I]` `[/I]`, `[U]` `[/U]`, `[Colour Red]`, `[Left]` `[Centre]` `[Right]`
`[Justify]`, `[Spacing 1.5]`, `[Indent 36 -18]` (points), `[Bullet]` `[Number]` `[/List]`, `[Heading 1]` `[/Heading]`, `[Tab]`, `[Page]`, `[Column]`. `[[` is a real bracket. What you type there is taken over when
you pause, or click into the page.

![Two panes](docs/panes.png)

A double click on the upper ruler opens the indents, one on the left ruler the page layout.

## Files

- **New** (Control N), **Open** (Control O), **Save** (Control S), **Save as** (Shift Control S). EdWord documents (`*.EWR`) keep everything. Any other file that EdWord can read opens as a new
  document, so that saving asks for a name.
- **New from template** makes a British or American letter or a newsletter, with the name and address that you give there. It remembers them.
- **Copy of this document** opens the same text in a second window, as a document of its own.
- **Import** and **Export** are windows that stay open. Import reads RTF, text, Markdown, 1st Word Plus and Protext, into a new window or at the cursor. Export writes a copy of the document that you
  used last, in these formats or as PDF. What does not apply to a format is grey.
- **Quit** (Control Q) and closing a window ask before anything is lost.

![Export](docs/export.png)

For PDF files *Text as text* writes the text with the standard fonts of PDF, with bookmarks and links. Without it each page is a picture of the fonts on the screen, as sharp as *Pictures* says.

**Print** (Control P) prints on the GDOS printer: all pages, this one, from one to another, or a list such as `1-3, 5, 8-`.

## Editing

Type as in any word processor. The cursor keys move; with Control the left and right ones go by words, and the upper and lower ones by pages. Hold Shift, or drag, to pick text; a double click picks a word.

- **Undo** (the Undo key) takes back up to 100 changes, **Redo** is Shift Undo.
- **Cut**, **Copy** and **Paste** (Control X, C, V) work with other programs, too. Cut without anything picked takes the whole paragraph. *Cut to slot* and its neighbours have ten more places, which last
  until EdWord ends; *Tools > Clipboard slots* shows them all in a window.
- **Column select** in the *Edit* menu, or Alternate while you drag, picks a block instead of lines.
- **A click with Control held down** opens a menu with what one wants most often at that place: headings, lists, cut, copy, paste, slots, bookmarks.
- **Bookmarks**: *Insert > Bookmark* sets one of ten, *View > Go to bookmark* goes there. Shift Alternate with a digit sets one too, and Alternate with the digit goes there.

**Find and replace** (Control F) stays open beside the text. *Find* goes to the next place, *Replace* changes the one that is picked and goes on, *All* changes them all in one step.
*As written* takes capitals into account. Control G or F3 finds the next one without the window.

![Find and replace](docs/find.png)

Find, spelling, the thesaurus, fonts, import, export and the drawing window can be closed with Control U or their close box. Control U in a document closes the document.

## Text, paragraphs and pages

**Fonts and colours.** Use the lists and buttons above the page, or *Style > Fonts*, which shows a sample before you press *Use*. The eight text colours are in the *Style* menu. With text picked
they change it; otherwise they are for what you type next.

![Fonts](docs/fonts.png)

**Paragraphs.** Alignment, spacing, indents and lists are in the *Paragraph* menu. They are for the paragraph with the cursor, or for all that are picked. *Indents* are in millimetres; a first line of
less than 0 hangs out to the left. *Wrap after columns* breaks lines after a number of letters, for text that has to keep a width.

**Headings.** Choose *Heading 1* to *3* in the list of styles. H1 to H3 in the margin are not printed. *Insert > Contents* writes a table of contents from them, and brings it up to date when you choose it again.

**Pages.** *File > Page layout* has the paper, the margins, one to four columns, and whether that is for the whole document, this page, or this page and those after it. *File > Header and footer* fills in
`{page}`, `{pages}`, `{date}`, `{time}`, `{file}` and `{chapter}`; `{|}` is between a left and a right part. *Insert > Page numbers* does the usual ones in one step. *Insert > New page* is Control Return, *New
column* Shift Control Return. F2 lays out all pages again.

## Tables and charts

*Insert > Table* asks for rows and columns. Tab goes to the next cell, Shift Tab back; in the last cell Tab makes a new row. *Insert > Table settings* changes the table at the cursor.

![Table settings](docs/table.png)

*Insert > Chart* makes a pie or bars of a table's numbers, flat or in 3D, above, below or beside it. The first row and the first column can have the names. The chart follows the numbers.
A click on it opens the same menu.

![A chart](docs/chart.png)

## Pictures and drawings

*Insert > Picture* reads GEM IMG, PNG and IFF pictures. *Insert > Drawing* makes an empty drawing and opens its window.

Click a picture or drawing to pick it. Drag it to move it, or one of its corners to change its size. The cursor keys move it a little, Delete removes it. A double click, or *Insert > Its properties*, has its
place and size in millimetres, a frame, whether it moves with the text, and how the text goes around it.

![A drawing](docs/drawing.png)

In the drawing window choose a shape and drag it on the paper. *Pick* chooses one that is there: drag it, or its corner. The menus beside have the fill, the thickness of the line and the
colour, for the shape that is picked and for new ones. The arrow puts it in front of the others, the cross deletes it. Every change shows in the document at once.

## Tools

**Spelling** (Control K) goes through the document from the cursor, once around. *Change* takes the word in the field: type it, or click a guess; a double click on a guess changes at once. *Leave it* goes on,
*Always* leaves the word alone until EdWord ends, *Learn it* adds it to your dictionary.

**Spelling as you type** underlines words that are not in the dictionary. Hold the mouse button on one for half a second and a menu has the guesses.

**Thesaurus** (Shift F7): the meanings of a word on the left, on the right words for the one that is chosen. A double click looks up that word, *Replace* puts it into the text. It is English only.

**Summary** counts pages, words and letters. **Load dictionary** and **New dictionary** are for up to four dictionaries of your own; choose in the menu which one learns.

**Preferences**:

![Preferences](docs/preferences.png)

| | |
|---|---|
| *General* | how dates are written; the colours of the pages on the screen; whether text has colours; the folder where files are; saving by itself |
| *Documents* | the paper of new documents; where paragraphs may break across pages |
| *Spelling* | the dictionary's language; underlining as you type |
| *PDF and print* | text as text in PDF files; how sharp pictures are; the most dots per inch when printing; printing in the background, with XGDOS |

A backup is written beside the document, with `.ASV` instead of `.EWR`. One without a name yet becomes `UNTITLD1.ASV` beside the program.

## Keys

| | |
|---|---|
| Control N, O, S, Shift Control S | new, open, save, save as |
| Control P, Shift Control P | print, print preview |
| Control U, W, Q | close, next window, quit |
| Control Z | make the window an icon |
| Undo, Shift Undo | undo, redo |
| Control X, C, V, A | cut, copy, paste, select all |
| Shift Control X, C, V | the same with a slot |
| Shift Control K | column select |
| Control F, G, Shift Control G | find and replace, find next, find previous |
| Control J; Control up, Control down | go to a page; a page back, a page on |
| Control D | the date |
| Control Return, Shift Control Return | new page, new column |
| Shift Control M, Shift Control B | set a bookmark, go to one |
| Control B, I, Shift Control U | bold, italic, underlined |
| Shift Control F | the Fonts window |
| Control L, E, R, Shift Control J | left, centred, right, both sides |
| F9, F10 | bullets, numbers |
| Control K, Shift F7 | spelling, thesaurus |
| F2 | lay out all pages again |
| F3, Shift F3 | find next, find previous |
| F4, F5 or Control Y, F6 | document, document and codes, codes |
| F7, F8, Shift F8 | smaller, larger, page width |
| Shift Control Y, Shift Control R | two panes, rulers |
| Alternate and a letter | the menus |

The documents stay usable while a dialog such as *Preferences* or *Find* is open: their windows can be moved, scrolled and written in.

In a dialog Return is the button with the thick frame and Undo is *Cancel*. Alternate with an underlined letter goes to that object, Tab to the next one.

## Scripts

The STREX port is `EDWORD.1`, with the commands of the other EdWord: `NEW`, `OPEN`, `SAVEAS`, `TEXT`, `FONTSIZE`, `FINDTEXT`, `SELECTALL`, `PDF`, `PRINT NOW`, `MENU name` and so on. Its scripts work here, too; if both programs
run, the second one is `EDWORD.2`.

## What is different from the other EdWord

- It is in English only.
- The menu of the right mouse button is on Control and a click.
- *Tile* arranges windows in one way. A window becomes an icon with its own box, or Control Z.
- The colours are those of SpIDE's themes, for all windows together. The other one's colour themes are not here, and neither is its own file selector.
- The tool bars cannot be switched off.
- Letters of bitmap fonts get into PDF files and to the printer through the VDI. While that is done one may see them for a moment in the screen's top left corner.

## Limits

They are those of the other EdWord: 32 documents at once, 255 different kinds of paragraphs, 48 tables with up to 12 columns, 64 pictures and drawings, and 16 shapes in each drawing.

MIT licence, Copyright (c) 2026 Francis C Bullen: see `../LICENSE`.
