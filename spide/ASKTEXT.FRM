; SpIDE form
form asktext "Text file" dialog 344 168 modal
label found 16 16 312 16 ""
label l1 16 48 80 16 "Letters:"
combo letters 104 48 224 16 "Find out\nAtari\nWindows\nUTF-8\nUTF-16"
label l2 16 76 80 16 "Each line:"
combo lines 104 76 224 16 "is a paragraph\nis joined with the next"
button ok 56 128 104 16 "OK" default close
button cancel 184 128 104 16 "Cancel" cancel
