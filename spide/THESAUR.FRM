; SpIDE form
form thesaur "Thesaurus" window 448 248 remember
label l1 16 16 72 16 "Word:"
edit word 96 16 208 16 "" max=31
button look 320 16 112 16 "Look up" click=on_thes_look
label status 16 40 416 16 ""
list means 16 64 200 128 "" change=on_thes_meaning
list same 232 64 200 128 "" change=on_thes_word click=on_thes_again
label l2 16 208 40 16 "Use:"
edit with 64 208 152 16 "" max=31
button use 232 208 96 16 "Replace" default click=on_thes_use
button shut 336 208 96 16 "Close" cancel
