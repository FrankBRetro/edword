; SpIDE form
form template "New from template" dialog 448 264 modal
label l1 16 16 80 16 "Kind:"
combo kind 104 16 232 16 "An empty document\nA letter, British\nA letter, American\nA newsletter"
label l2 16 52 80 16 "Name:"
edit name 104 52 328 16 "" max=40
label l3 16 80 80 16 "Address:"
edit a1 104 80 328 16 "" max=40
edit a2 104 104 328 16 "" max=40
edit a3 104 128 328 16 "" max=40
label l4 16 160 80 16 "Title:"
edit title 104 160 328 16 "" max=40 hint="Of the newsletter"
button ok 112 220 104 16 "OK" default close
button cancel 232 220 104 16 "Cancel" cancel
