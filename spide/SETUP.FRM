; SpIDE form
form setup "Preferences" dialog 432 296 modal
tabs page 8 8 416 240 "General\nDocuments\nSpelling\nPDF and print"
label l1 24 44 104 16 "Date:" page=1
combo date 136 44 272 16 "" page=1
label l2 24 72 104 16 "Page colours:" page=1
combo display 136 72 176 16 "Black on white\nWhite on black\nGreen\nAmber" page=1
check colours 24 100 384 16 "Text colours in the menu" page=1
label l3 24 128 104 16 "Folder:" page=1
edit folder 136 128 272 16 "" max=40 page=1 hint="Where Open and Save start"
check backup 24 160 200 16 "Save by itself every" page=1
spin minutes 232 160 64 16 "1 99" page=1
label l4 304 160 80 16 "minutes" page=1
radio copy 48 182 360 16 "as a backup beside the document (NAME.ASV)" page=1
radio itself 48 204 280 16 "the document itself" page=1
label l5 24 44 104 16 "Paper:" page=2
combo paper 136 44 120 16 "A4\nLetter\nA5\nLegal" page=2
check across 272 44 136 16 "Landscape" page=2
label l6 24 80 384 16 "Where paragraphs may break across pages:" page=2
combo keep 24 100 320 16 "Anywhere\nNo single lines\nNot at all: they stay together" page=2
label l7 24 44 104 16 "Dictionary:" page=3
combo dictionary 136 44 176 16 "English\nDeutsch\nEspanol\nItaliano\nFrancais\nCestina" page=3
check live 24 72 384 16 "Underline mistakes while I type" page=3
check text 24 44 384 16 "Text stays text in PDF files, with links" page=4
label l8 24 72 136 16 "Pictures in PDF:" page=4
combo pdf 176 72 176 16 "As on the screen\n150 dpi\n300 dpi\n600 dpi\n1200 dpi" page=4
label l9 24 104 136 16 "Print with:" page=4
combo dpi 176 104 176 16 "All the printer can\n150 dpi\n300 dpi\n600 dpi\n1200 dpi" page=4
check behind 24 136 384 16 "Print in the background, with XGDOS" page=4
button ok 104 264 104 16 "OK" default close
button cancel 224 264 104 16 "Cancel" cancel
