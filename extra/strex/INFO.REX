/* INFO.REX - asks EdWord for results: its version and the name of the
   active document.  Also shows what happens when EdWord or REXXD is not
   running (error 13).   RX INFO */
options results
signal on syntax
address 'EDWORD.1'
'VERSION'
say 'Running:' result
'FILENAME'
select
    when rc > 0 then say 'No document is open.'
    when result = '' then say 'The active document has not been saved yet.'
    otherwise say 'Active document:' result
end
exit 0

syntax:
if rc = 13 then say 'EdWord is not running (or REXXD, which finds it, is not).'
else say 'Error' rc':' errortext(rc)
exit 10
