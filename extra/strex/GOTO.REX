/* GOTO.REX - moves the active document to a page and brings EdWord to
   the front.   RX GOTO 3     (no number: the next page) */
arg page
address 'EDWORD.1'
options failat 11               /* we check RC ourselves */
if page = '' then 'NEXTPAGE'
else 'GOTOPAGE' page
if rc > 0 then say 'No such page, or no document open.'
'ACTIVATE'
