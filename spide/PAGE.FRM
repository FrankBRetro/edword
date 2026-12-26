; SpIDE form
form sheet "Page layout" dialog 392 296 modal
label l1 16 16 56 16 "Paper:"
combo paper 80 16 120 16 "A4\nLetter\nA5\nLegal"
check across 224 16 136 16 "Landscape"
box b1 16 48 360 88 "Margins, in mm"
label l2 32 72 64 16 "Top:"
spin top 104 72 72 16 "0 300"
label l3 200 72 64 16 "Bottom:"
spin bottom 272 72 72 16 "0 300"
label l4 32 104 64 16 "Left:"
spin left 104 104 72 16 "0 300"
label l5 200 104 64 16 "Right:"
spin right 272 104 72 16 "0 300"
label l6 16 152 72 16 "Columns:"
spin columns 104 152 56 16 "1 4"
label l7 200 152 64 16 "Gap:"
spin gap 272 152 72 16 "0 100"
label l8 16 176 224 16 "Wrap after so many letters:"
spin wrap 272 176 72 16 "0 250" hint="0: only at the margin"
label l9 16 204 96 16 "This is for:"
combo what 120 204 224 16 "The whole document\nThis page\nThis page and those after it"
button ok 80 256 104 16 "OK" default close
button cancel 208 256 104 16 "Cancel" cancel
