; SpIDE form
form prn "Print" dialog 376 256 modal
label printer 16 12 344 16 ""
box b1 16 36 344 112 "Pages"
radio all 32 56 200 16 "All" checked
radio this 32 78 200 16 "This one"
radio part 32 100 72 16 "From"
spin from 112 100 72 16 "1 9999"
label l1 200 100 24 16 "to"
spin to 232 100 72 16 "1 9999"
radio some 32 122 72 16 "These:"
edit list 112 122 232 16 "1" max=40 hint="For example 1-3, 5, 8-"
label l2 16 160 72 16 "Copies:"
spin copies 96 160 64 16 "1 99"
check colour 192 160 160 16 "In colour"
button ok 72 216 104 16 "Print" default close
button cancel 200 216 104 16 "Cancel" cancel
