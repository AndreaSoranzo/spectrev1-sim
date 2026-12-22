# comment
        addi x1, x0, 10   # init
loop:   lw   x2, 0(x1)
        sw   x2, 4(x1)
        blt  x0, x1, end
        cbo.flush 0(x1)
        jal  x0, loop
end:    rdcycle x3
        fence
        ecall