; SpIDE form
form objprop "Picture" dialog 392 256 modal
box b1 16 8 360 80 "In mm"
label l1 32 32 48 16 "Left:"
spin left 88 32 72 16 "0 2000"
label l2 200 32 64 16 "Top:"
spin top 272 32 72 16 "0 2000"
label l3 32 60 48 16 "Width:"
spin wide 88 60 72 16 "1 2000"
label l4 200 60 64 16 "Height:"
spin high 272 60 72 16 "1 2000"
label l5 16 104 56 16 "Page:"
spin page 88 104 72 16 "1 9999"
label l6 16 132 56 16 "Text:"
combo wrap 88 132 240 16 "Goes over it\nGoes around its box\nGoes around its shape"
check frame 16 160 160 16 "With a frame"
check moves 16 180 240 16 "Moves with the text"
button ok 16 224 80 16 "OK" default close
button edit 108 224 80 16 "Edit" close
button remove 200 224 80 16 "Delete" close
button cancel 292 224 80 16 "Cancel" cancel
