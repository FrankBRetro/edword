; SpIDE form
form main "EdWord" window 440 140 sizable frame=title,close,full,size,icon,right,bottom resize=on_main_resize front=on_main_front iconify=on_main_iconify
toolbar bar 0 0 376 24 "=NEW.IMG ~New\n=OPEN.IMG ~Open\n=SAVE.IMG ~Save\n=PRINT.IMG ~Print\n=E_PREV.IMG ~Print preview!\n=E_PDF.IMG ~PDF file\n-\n=E_UNDO.IMG ~Undo\n=E_REDO.IMG ~Redo\n-\n=CUT.IMG ~Cut\n=COPY.IMG ~Copy\n=PASTE.IMG ~Paste\n-" click=on_bar
toolbar more 376 0 64 24 "=FIND.IMG ~Find and replace\n=E_SPELL.IMG ~Spelling\n-\n=E_TABLE.IMG ~Table\n=E_BREAK.IMG ~New page\n-\n=E_CODES.IMG ~Text and codes!\n=E_SPLIT.IMG ~Two panes!\n=E_RULER.IMG ~Rulers!\n=E_GUIDE.IMG ~Guides!" across=stretch click=on_more
combo style 4 28 104 16 "Body text\nHeading 1\nHeading 2\nHeading 3" change=on_style hint="What the paragraph is: headings go into the contents"
combo font 112 28 168 16 "System" change=on_font hint="The font of the picked text, or of what is typed next"
combo size 284 28 56 16 "8\n9\n10\n12\n14\n18\n24\n36\nOther..." change=on_size hint="The size in points"
combo zoom 344 28 72 16 "50 %\n75 %\n100 %\n125 %\n150 %\n200 %\n300 %\n400 %\n500 %\nWidth\nPage" change=on_zoom hint="How large the pages are shown"
toolbar looks 420 24 20 24 "=E_BOLD.IMG ~Bold!\n=E_ITALIC.IMG ~Italic!\n=E_UNDER.IMG ~Underlined!\n-\n=E_LEFT.IMG ~Left!\n=E_CENTRE.IMG ~Centred!\n=E_RIGHT.IMG ~Right!\n=E_FULL.IMG ~Both sides!\n-\n=E_BULLET.IMG ~Bullets!\n=E_NUMBER.IMG ~Numbers!" across=stretch click=on_looks
canvas page 0 48 440 72 "" across=stretch down=stretch draw=on_page_draw click=on_page_click
label info 4 122 432 16 "" across=stretch down=bottom
