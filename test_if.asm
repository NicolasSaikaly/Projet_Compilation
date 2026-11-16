.start
push 1
push 1
cmpeq
jumpf fin0
push 1
push 2
cmpeq
jumpf sinon1
push 3
dbg
jump fin1
.sinon1
push 5
dbg
.fin1
.fin0
halt
