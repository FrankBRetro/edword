; SpIDE form
form seek "Find and replace" window 440 160 remember
label l1 16 16 72 16 "Find:"
edit what 96 16 328 16 "" max=40
label l2 16 40 72 16 "Replace:"
edit with 96 40 328 16 "" max=40
check case 96 66 120 16 "As written"
check word 224 66 120 16 "Whole word"
check back 352 66 80 16 "Back"
label status 16 92 408 16 ""
button next 16 124 96 16 "Find" default click=on_find_next
button one 120 124 96 16 "Replace" click=on_find_one
button all 224 124 96 16 "All" click=on_find_all
button shut 328 124 96 16 "Close" cancel
