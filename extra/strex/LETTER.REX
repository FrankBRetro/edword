/* LETTER.REX - starts a letter: today's date and the greeting, with the
   cursor left where the letter itself goes.
     RX LETTER Mrs Smith       (without a name: "Sir or Madam") */
parse arg who
if who = '' then who = 'Sir or Madam'
address 'EDWORD.1'
'NEW'
'TEXT' date()
'NEWLINE'
'NEWLINE'
'TEXT Dear' who','
'NEWLINE'
'NEWLINE'
'ACTIVATE'
