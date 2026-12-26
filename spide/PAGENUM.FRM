; SpIDE form
form pagenum "Page numbers" dialog 336 192 modal
label l1 16 16 72 16 "Where:"
combo where 96 16 136 16 "At the top\nAt the bottom"
label l2 16 44 72 16 "Side:"
combo side 96 44 136 16 "Left\nCentred\nRight"
label l3 16 72 72 16 "Looks:"
combo looks 96 72 136 16 "1\nPage 1\nPage 1 of 3\n- 1 -"
check first 96 100 224 16 "On the first page, too"
button ok 16 152 88 16 "OK" default close
button remove 120 152 96 16 "Remove" close
button cancel 232 152 88 16 "Cancel" cancel
