; SpIDE form
form spl "Spelling" window 440 200 remember
label status 16 12 408 16 ""
label l1 16 40 72 16 "Change:"
edit word 96 40 208 16 "" max=31
list guess 96 64 208 88 "" change=on_spell_guess click=on_spell_change
button change 320 40 104 16 "Change" default click=on_spell_change
button skip 320 64 104 16 "Leave it" click=on_spell_skip
button never 320 88 104 16 "Always" click=on_spell_always hint="Leaves this word as it is until the program ends"
button learn 320 112 104 16 "Learn it" click=on_spell_learn hint="Into the user's dictionary"
button shut 320 168 104 16 "Close" cancel
