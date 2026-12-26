; SpIDE form
form imp "Import" window 344 248 remember front=on_import_front
label l1 16 16 72 16 "File is:"
combo type 104 16 224 16 "What it turns out to be\nRTF\nText\nMarkdown\n1st Word Plus\nProtext" change=on_import_type
label l2 16 44 80 16 "Letters:"
combo letters 104 44 224 16 "Find out\nAtari\nWindows\nUTF-8\nUTF-16"
label l3 16 72 80 16 "Each line:"
combo lines 104 72 224 16 "is a paragraph\nis joined with the next"
label l4 16 100 80 16 "Goes to:"
combo into 104 100 224 16 "a new window\nthe cursor in this document"
label status 16 140 312 16 ""
button go 48 200 120 16 "Import..." default click=on_import_go
button shut 184 200 104 16 "Close" cancel
