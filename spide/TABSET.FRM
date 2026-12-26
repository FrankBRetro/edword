; SpIDE form
form tabset "Table settings" dialog 456 280 modal
label l1 16 16 72 16 "Rows:"
spin rows 96 16 72 16 "1 200"
label l2 200 16 72 16 "Columns:"
spin columns 280 16 72 16 "1 12"
check grid 16 48 200 16 "With lines"
label l3 16 80 400 16 "How wide the columns are, in mm:"
spin w0 16 104 64 16 "0 500" tag=0
spin w1 88 104 64 16 "0 500" tag=1
spin w2 160 104 64 16 "0 500" tag=2
spin w3 232 104 64 16 "0 500" tag=3
spin w4 304 104 64 16 "0 500" tag=4
spin w5 376 104 64 16 "0 500" tag=5
spin w6 16 128 64 16 "0 500" tag=6
spin w7 88 128 64 16 "0 500" tag=7
spin w8 160 128 64 16 "0 500" tag=8
spin w9 232 128 64 16 "0 500" tag=9
spin w10 304 128 64 16 "0 500" tag=10
spin w11 376 128 64 16 "0 500" tag=11
button rowins 16 168 136 16 "Insert a row" close
button colins 160 168 136 16 "Insert a column" close
button tabdel 304 168 136 16 "Delete the table" close
button rowdel 16 192 136 16 "Delete the row" close
button coldel 160 192 136 16 "Delete column" close
button ok 112 244 104 16 "OK" default close
button cancel 240 244 104 16 "Cancel" cancel
