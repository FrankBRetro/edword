; SpIDE form
form fnt "Fonts" window 424 280 remember
list font 16 16 232 160 "" change=on_fonts_look
list size 264 16 64 160 "6\n8\n9\n10\n11\n12\n14\n16\n18\n20\n24\n28\n36\n48\n72" change=on_fonts_look
check bold 344 16 72 16 "Bold" click=on_fonts_look
check italic 344 40 72 16 "Italic" click=on_fonts_look
check under 344 64 72 16 "Line" click=on_fonts_look hint="Underlined"
canvas sample 16 184 392 48 "" draw=on_fonts_draw
button use 72 248 120 16 "Use" default click=on_fonts_use
button shut 224 248 120 16 "Close" cancel
