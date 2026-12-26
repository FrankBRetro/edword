# EdWord for SpriNTtoMac

The word processor with an interface made with SpIDE from the [spasm](https://github.com/FrankBRetro/spasm) project, for
[SpriNTtoMac](https://github.com/FrankBRetro/SpriNTtoMac). The EdWord in the folder above is as it was.

![A document](docs/document.png)

**It is experimental**: see the [manual](MANUAL.md).

The word processor itself is the same: `CORE.C`, `GEMWIN.C` and the others only take in the sources of the folder above, so that documents (`*.EWR`), dictionaries, script commands
and what a key does are those of the other EdWord. The windows, the menu, the tool bars and all dialogs are new.

![Text and codes](docs/codes.png)

- Each document has a window with its tool bars, lists for the style, font, size and zoom, and a status line.
- *View* has the text with its codes, the codes alone, two panes, rulers, guides and the pages as they are printed (*File > Print preview*).
- A click with Control held down opens the menu that the other EdWord has on the right mouse button.
- *Find*, *Spelling*, *Thesaurus*, *Fonts*, *Import* and *Export* stay open beside the documents. Control-U closes what is in front.
- Hints, keyboard control for everything, the looks of other systems and see-through windows: *Window > Theme...* The rulers and what is around the pages take the theme's colours.

![A drawing](docs/drawing.png)

Different from the other one:

- It is in English only. The dictionaries of all languages can be used: *Tools > Preferences > Spelling*.
- There is no resource file, and there are no colour themes of its own.
- Letters of bitmap fonts get into PDF files and to printers through the VDI, not through Line-A.
- Its settings are in `SETTINGS.INF`, and where its windows are in `EDWORD.INF`, both beside the program.

`EDWORD.DIC`, `EDWORD.THS` and `USER.UDC` can be beside the program or in the folder above it, where the other EdWord has them.

## Build

    make          EDWORD.PRG, for a 68030, with spcc and spasm from ../../spasm
    make test     on the simulated Atari

In SpIDE on the Atari: open `EDWORD.PRJ` and choose *Build*. The sources of the folder above have to be there.

MIT licence, Copyright (c) 2026 Francis C Bullen: see `../LICENSE`.
