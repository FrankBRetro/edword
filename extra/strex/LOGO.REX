/* LOGO.REX - puts a picture (GEM IMG, PNG or IFF) in the top right
   corner of the active document's page, 30 mm wide, with the text
   flowing round it, and says where it went.
     RX LOGO C:\PICS\LOGO.IMG        (a second number: the width in mm) */
parse arg name width .
if name = '' then do
    say 'Which picture?  RX LOGO file [width]'
    exit 5
end
if width = '' then width = 30
options results
options failat 11                   /* we check RC ourselves */
address 'EDWORD.1'
'PICTURE "'name'"'
if rc > 0 then do
    say 'Could not insert' name '(no document open, or not a picture)'
    exit 10
end
say 'Picture' result 'inserted.'
'PICTURESIZE' width                 /* the height in proportion */
'PICTUREINFO'
parse var result page x y w h wrap
/* 15 mm from the right and top edges of an A4 page (210 mm wide) */
'PICTUREPOS' 210 - 15 - w 15
'PICTUREWRAP BOX'
'PICTUREINFO'
parse var result page x y w h wrap
say 'On page' page 'at' x','y 'mm,' w 'x' h 'mm, text wrap' wrap'.'
