; SpIDE form
form exp "Export" window 344 280 remember front=on_export_front
label doc 16 12 312 16 ""
label l1 16 40 80 16 "As:"
combo type 104 40 224 16 "RTF\nText\nMarkdown\n1st Word Plus\nProtext\nPDF" change=on_export_type
label l2 16 68 80 16 "Letters:"
combo letters 104 68 224 16 "Atari\nWindows\nUTF-8\nUTF-16"
label l3 16 96 80 16 "Line ends:"
combo lines 104 96 224 16 "CR LF (Atari, Windows)\nLF (Unix, macOS)"
label l4 16 124 80 16 "Pictures:"
combo dpi 104 124 224 16 "As on the screen\n150 dpi\n300 dpi\n600 dpi\n1200 dpi"
check text 104 148 224 16 "Text as text"
label status 16 184 312 16 ""
button go 48 236 120 16 "Export..." default click=on_export_go
button shut 184 236 104 16 "Close" cancel
