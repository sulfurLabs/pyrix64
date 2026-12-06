# pyrix64 test program
# using pyx assembler.

$BITS 64 #only supported rn

$SECTION :TEXT
    START:
        MOVI r1, 7
        MOVI r2, 1
        MOVI r3, 0

        AND r4, r1, r2
        BEQ r4, r3, EVEN

    ODD:
        MOVI r5, 1
        JUMP MEMORY_TEST

    EVEN:
        MOVI r5, 0

    MEMORY_TEST:
        LOAD r6, DATA_VALUE
        LOAD r7, RO_VALUE

        MOVI r2, 99
        STORE r2, BUFFER
        LOAD r3, BUFFER

        HALT


$SECTION :RODATA
    RO_VALUE:
        DQ 0x1122334455667788

$SECTION :IDATA
    DATA_VALUE:
        DQ 123456789


$SECTION :NDATA
    BUFFER:
