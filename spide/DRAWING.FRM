; SpIDE form
form drawing "Drawing" window 720 424 remember close=on_drawing_close
toolbar tools 0 0 352 24 "Pick?\nBox?\nRound?\nOval?\nLine?\nTriangle?\nFree?" click=on_drawing_tool
toolbar looks 352 0 296 24 "None:None;White;Grey;Solid\nLine 1:0;1;2;3;4;5\nColour:Black;Red;Green;Blue;Cyan;Magenta;Yellow;Grey" click=on_drawing_style
toolbar order 648 0 72 24 "=UP.IMG ~To the front\n=DELETE.IMG ~Delete" click=on_drawing_order
canvas page 0 24 720 400 "" draw=on_drawing_draw click=on_drawing_click
