; SpIDE form
form headfoot "Header and footer" dialog 520 248 modal
label l1 16 16 64 16 "Header:"
edit head 88 16 416 16 "" max=56
combo headside 88 40 120 16 "Left\nCentred\nRight"
label l2 16 72 64 16 "Footer:"
edit foot 88 72 416 16 "" max=56
combo footside 88 96 120 16 "Left\nCentred\nRight"
label l3 16 128 64 16 "Size:"
spin size 88 128 64 16 "4 150"
check first 176 128 240 16 "On the first page, too"
label l4 16 160 488 16 "{page} {pages} {date} {time} {file} {chapter} are filled in."
label l5 16 176 488 16 "{|} is between a left and a right part."
button ok 144 212 104 16 "OK" default close
button cancel 272 212 104 16 "Cancel" cancel
