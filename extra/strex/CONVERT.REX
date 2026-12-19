/* CONVERT.REX - converts documents (RTF, 1st Word Plus, text...) to
   EdWord's own .EWR files, next to the originals.
     RX CONVERT C:\OLD\NOTES.RTF C:\OLD\LIST.TXT
   Names with spaces need quotes:  RX CONVERT "C:\MY DOCS\A.RTF" */
parse arg files
if files = '' then do
    say 'Which files?  RX CONVERT file [file...]'
    exit 5
end
address 'EDWORD.1'
options failat 11               /* we check RC ourselves */
done = 0
do while files ~= ''
    files = strip(files, 'L')
    if left(files, 1) = '"' then parse var files '"' name '"' files
    else parse var files name files
    'OPEN "'name'"'
    if rc > 0 then do
        say 'Cannot open' name
        iterate
    end
    dot = lastpos('.', name)
    if dot > lastpos('\', name) then new = left(name, dot - 1)'.EWR'
    else new = name'.EWR'
    if upper(new) = upper(name) then do     /* already an .EWR: leave it */
        'CLOSE'
        iterate
    end
    'SAVEAS "'new'"'
    if rc = 0 then do
        say name '->' new
        done = done + 1
    end
    else say 'Could not save' new
    'CLOSE'
end
say done 'converted.'
