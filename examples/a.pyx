# pyrix64 test program
# using pyx assembler.

START:
    MOVI r1, 7
    MOVI r2, 1
    MOVI r3, 0

    AND r4, r1, r2
    BEQ r4, r3, EVEN

ODD:
    MOVI r5, 1
    JUMP END

EVEN:
    MOVI r5, 0

END:
    HALT
