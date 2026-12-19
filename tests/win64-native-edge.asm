; Native-only Win64 ABI edges for tests/win64-native-edge.c (plans/win64-unannotated-fnptr-abi-design.md
; section 4).  Assembled by ml64 into win64edge.dll next to tests/win64-native-edge-host.c; never built by CX.
;
; edge_home(a, b, c, d)  returns -1000 when rsp was not 16-byte aligned before the call; otherwise it
;                        overwrites all four home slots the caller must own and returns a + b + c + d.
; edge_seed(cb, x, bad)  seeds every MS nonvolatile register (rbx, rbp, rsi, rdi, r12-r15 and both
;                        lanes of xmm6-xmm15), calls cb(x), stores in *bad a mask of the registers cb
;                        did not preserve (bit 0 rbx, 1 rbp, 2 rsi, 3 rdi, 4-7 r12-r15, 8-17 xmm6-xmm15)
;                        and returns cb's result.

SEEDXMM MACRO reg, lo, hi
    mov r11, lo
    movq reg, r11
    mov r11, hi
    pinsrq reg, r11, 1
ENDM

CHKGPR MACRO reg, seed, bit
    LOCAL ok
    mov r11, seed
    cmp reg, r11
    je ok
    or r10d, bit
ok:
ENDM

CHKXMM MACRO reg, lo, hi, bit
    LOCAL bad, ok
    mov r11, lo
    movq rcx, reg
    cmp rcx, r11
    jne bad
    mov r11, hi
    pextrq rcx, reg, 1
    cmp rcx, r11
    je ok
bad:
    or r10d, bit
ok:
ENDM

.code

edge_home PROC
    lea rax, [rsp+8]
    test al, 15
    jnz misaligned
    mov qword ptr [rsp+8], -1
    mov qword ptr [rsp+16], -1
    mov qword ptr [rsp+24], -1
    mov qword ptr [rsp+32], -1
    lea eax, [rcx+rdx]
    add eax, r8d
    add eax, r9d
    ret
misaligned:
    mov eax, -1000
    ret
edge_home ENDP

edge_seed PROC FRAME
    push rbx
    .pushreg rbx
    push rbp
    .pushreg rbp
    push rsi
    .pushreg rsi
    push rdi
    .pushreg rdi
    push r12
    .pushreg r12
    push r13
    .pushreg r13
    push r14
    .pushreg r14
    push r15
    .pushreg r15
    sub rsp, 200                      ; home 32, xmm6-xmm15 160, bad 8: rsp is 16-byte aligned
    .allocstack 200
    movaps xmmword ptr [rsp+32], xmm6
    .savexmm128 xmm6, 32
    movaps xmmword ptr [rsp+48], xmm7
    .savexmm128 xmm7, 48
    movaps xmmword ptr [rsp+64], xmm8
    .savexmm128 xmm8, 64
    movaps xmmword ptr [rsp+80], xmm9
    .savexmm128 xmm9, 80
    movaps xmmword ptr [rsp+96], xmm10
    .savexmm128 xmm10, 96
    movaps xmmword ptr [rsp+112], xmm11
    .savexmm128 xmm11, 112
    movaps xmmword ptr [rsp+128], xmm12
    .savexmm128 xmm12, 128
    movaps xmmword ptr [rsp+144], xmm13
    .savexmm128 xmm13, 144
    movaps xmmword ptr [rsp+160], xmm14
    .savexmm128 xmm14, 160
    movaps xmmword ptr [rsp+176], xmm15
    .savexmm128 xmm15, 176
    .endprolog
    mov [rsp+192], r8
    mov rax, rcx
    mov ecx, edx
    mov rbx, 0B1B1B1B1B1B1B101h
    mov rbp, 0B2B2B2B2B2B2B202h
    mov rsi, 0B3B3B3B3B3B3B303h
    mov rdi, 0B4B4B4B4B4B4B404h
    mov r12, 0B5B5B5B5B5B5B505h
    mov r13, 0B6B6B6B6B6B6B606h
    mov r14, 0B7B7B7B7B7B7B707h
    mov r15, 0B8B8B8B8B8B8B808h
    SEEDXMM xmm6, 0C6C6C6C6C6C6C606h, 0D6D6D6D6D6D6D606h
    SEEDXMM xmm7, 0C7C7C7C7C7C7C707h, 0D7D7D7D7D7D7D707h
    SEEDXMM xmm8, 0C8C8C8C8C8C8C808h, 0D8D8D8D8D8D8D808h
    SEEDXMM xmm9, 0C9C9C9C9C9C9C909h, 0D9D9D9D9D9D9D909h
    SEEDXMM xmm10, 0CACACACACACACA0Ah, 0DADADADADADADA0Ah
    SEEDXMM xmm11, 0CBCBCBCBCBCBCB0Bh, 0DBDBDBDBDBDBDB0Bh
    SEEDXMM xmm12, 0CCCCCCCCCCCCCC0Ch, 0DCDCDCDCDCDCDC0Ch
    SEEDXMM xmm13, 0CDCDCDCDCDCDCD0Dh, 0DDDDDDDDDDDDDD0Dh
    SEEDXMM xmm14, 0CECECECECECECE0Eh, 0DEDEDEDEDEDEDE0Eh
    SEEDXMM xmm15, 0CFCFCFCFCFCFCF0Fh, 0DFDFDFDFDFDFDF0Fh
    call rax
    xor r10d, r10d
    CHKGPR rbx, 0B1B1B1B1B1B1B101h, 1
    CHKGPR rbp, 0B2B2B2B2B2B2B202h, 2
    CHKGPR rsi, 0B3B3B3B3B3B3B303h, 4
    CHKGPR rdi, 0B4B4B4B4B4B4B404h, 8
    CHKGPR r12, 0B5B5B5B5B5B5B505h, 16
    CHKGPR r13, 0B6B6B6B6B6B6B606h, 32
    CHKGPR r14, 0B7B7B7B7B7B7B707h, 64
    CHKGPR r15, 0B8B8B8B8B8B8B808h, 128
    CHKXMM xmm6, 0C6C6C6C6C6C6C606h, 0D6D6D6D6D6D6D606h, 100h
    CHKXMM xmm7, 0C7C7C7C7C7C7C707h, 0D7D7D7D7D7D7D707h, 200h
    CHKXMM xmm8, 0C8C8C8C8C8C8C808h, 0D8D8D8D8D8D8D808h, 400h
    CHKXMM xmm9, 0C9C9C9C9C9C9C909h, 0D9D9D9D9D9D9D909h, 800h
    CHKXMM xmm10, 0CACACACACACACA0Ah, 0DADADADADADADA0Ah, 1000h
    CHKXMM xmm11, 0CBCBCBCBCBCBCB0Bh, 0DBDBDBDBDBDBDB0Bh, 2000h
    CHKXMM xmm12, 0CCCCCCCCCCCCCC0Ch, 0DCDCDCDCDCDCDC0Ch, 4000h
    CHKXMM xmm13, 0CDCDCDCDCDCDCD0Dh, 0DDDDDDDDDDDDDD0Dh, 8000h
    CHKXMM xmm14, 0CECECECECECECE0Eh, 0DEDEDEDEDEDEDE0Eh, 10000h
    CHKXMM xmm15, 0CFCFCFCFCFCFCF0Fh, 0DFDFDFDFDFDFDF0Fh, 20000h
    mov r8, [rsp+192]
    mov [r8], r10d
    movaps xmm6, xmmword ptr [rsp+32]
    movaps xmm7, xmmword ptr [rsp+48]
    movaps xmm8, xmmword ptr [rsp+64]
    movaps xmm9, xmmword ptr [rsp+80]
    movaps xmm10, xmmword ptr [rsp+96]
    movaps xmm11, xmmword ptr [rsp+112]
    movaps xmm12, xmmword ptr [rsp+128]
    movaps xmm13, xmmword ptr [rsp+144]
    movaps xmm14, xmmword ptr [rsp+160]
    movaps xmm15, xmmword ptr [rsp+176]
    add rsp, 200
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret
edge_seed ENDP

END
