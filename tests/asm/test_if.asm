.start
push 1
push 1
cmpeq
jumpf sinon0
push 3
dbg
push 4
dbg
jump fin0
.sinon0
push 5
dbg
.fin0
halt
