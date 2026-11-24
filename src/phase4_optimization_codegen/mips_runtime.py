"""MIPS runtime library, appended to every generated program.

RUNTIME_DATA goes into the .data section, RUNTIME_ASM into .text.

Register contract (decision P9): every routine may clobber only
    $v0 $v1 $a0-$a3 $t8 $t9 $at $f0 $f2 $f12 $f14 $f16 $f18 $f30
and never touches $t0-$t7, $s0-$s7 or the odd float registers on their own.
Routines that call other routines save $ra on the stack.

Internal contract (runtime only): __peekc, __isws and __skipws never touch
$a2/$a3, so the readers keep their small state there instead of on the stack.

Input is read with syscall 8 (one line at a time) into __rbuf, because the
SPIM syscalls 5/6 consume a whole line and cannot do scanf("%d %d").
Float printing is done by hand (SPIM syscall 2 does not print like C "%f").
"""

# Every character read is "consumed" by this sequence (uses only $t8).
_ADV = "lw $t8, __rpos\n    addiu $t8, $t8, 1\n    sw $t8, __rpos"

RUNTIME_DATA = """\
        .align 2
__rbuf: .space 256
__rlen: .word 0
__rpos: .word 0
        .align 3
__k_2p23: .double 8388608.0
__k_1e6:  .double 1000000.0
__k_half: .double 0.5
__k_one:  .double 1.0
__k_ten:  .double 10.0
__s_inf:  .asciiz "inf"
__s_nan:  .asciiz "nan"
        .align 2
"""

_ASM = """\
# ---- __peekc: $v0 = next input byte (0..255) without consuming, -1 at EOF.
#      clobbers $v0 $v1 $a0 $a1 $t8 $t9
__peekc:
    lw   $t8, __rpos
    lw   $t9, __rlen
    blt  $t8, $t9, __pk_have
    li   $v0, 8
    la   $a0, __rbuf
    li   $a1, 255
    syscall
    la   $t8, __rbuf
__pk_len:
    lb   $v1, 0($t8)
    beqz $v1, __pk_end
    addiu $t8, $t8, 1
    b    __pk_len
__pk_end:
    la   $v1, __rbuf
    subu $t9, $t8, $v1
    sw   $t9, __rlen
    sw   $zero, __rpos
    move $t8, $zero
    bnez $t9, __pk_have
    li   $v0, -1
    jr   $ra
__pk_have:
    la   $v1, __rbuf
    addu $v1, $v1, $t8
    lbu  $v0, 0($v1)
    jr   $ra

# ---- __isws: $v0 = char (or -1). $t9 = 1 if it is whitespace (32, 9..13).
#      leaf; clobbers $t8 $t9
__isws:
    li   $t9, 1
    li   $t8, 32
    beq  $v0, $t8, __iw_ret
    addiu $t8, $v0, -9
    sltiu $t9, $t8, 5
__iw_ret:
    jr   $ra

# ---- __skipws: consume whitespace; stops at EOF or the first other byte.
__skipws:
    addiu $sp, $sp, -8
    sw   $ra, 4($sp)
__sw_loop:
    jal  __peekc
    bltz $v0, __sw_done
    jal  __isws
    beqz $t9, __sw_done
    @ADV
    b    __sw_loop
__sw_done:
    lw   $ra, 4($sp)
    addiu $sp, $sp, 8
    jr   $ra

# ---- __at_eof: $v0 = 1 if only white space is left in the input, else 0.
__at_eof:
    addiu $sp, $sp, -8
    sw   $ra, 4($sp)
    jal  __skipws
    jal  __peekc
    slt  $v0, $v0, $zero
    lw   $ra, 4($sp)
    addiu $sp, $sp, 8
    jr   $ra

# ---- __read_int: $v0 = next integer (optional sign, digits, wraps like int).
#      no digits -> 0. State: $a2 = value, $a3 = negative flag.
__read_int:
    addiu $sp, $sp, -8
    sw   $ra, 4($sp)
    jal  __skipws
    move $a2, $zero
    move $a3, $zero
    jal  __peekc
    li   $t8, 45
    bne  $v0, $t8, __ri_plus
    li   $a3, 1
    b    __ri_sign
__ri_plus:
    li   $t8, 43
    bne  $v0, $t8, __ri_digit
__ri_sign:
    @ADV
__ri_digit:
    jal  __peekc
    addiu $t8, $v0, -48
    sltiu $t9, $t8, 10
    beqz $t9, __ri_end
    sll  $t9, $a2, 3
    sll  $v1, $a2, 1
    addu $a2, $t9, $v1
    addu $a2, $a2, $t8
    @ADV
    b    __ri_digit
__ri_end:
    move $v0, $a2
    beqz $a3, __ri_ret
    subu $v0, $zero, $v0
__ri_ret:
    lw   $ra, 4($sp)
    addiu $sp, $sp, 8
    jr   $ra

# ---- __read_char: $v0 = next byte, sign-extended like C char; -1 at EOF.
__read_char:
    addiu $sp, $sp, -8
    sw   $ra, 4($sp)
    jal  __peekc
    bltz $v0, __rc_ret
    @ADV
    sll  $v0, $v0, 24
    sra  $v0, $v0, 24
__rc_ret:
    lw   $ra, 4($sp)
    addiu $sp, $sp, 8
    jr   $ra

# ---- __read_str: $a0 = destination. Copies the next whitespace-delimited
#      token and NUL-terminates it (empty string at EOF). $a2 = write cursor.
__read_str:
    addiu $sp, $sp, -8
    sw   $ra, 4($sp)
    move $a2, $a0
    jal  __skipws
__rs_loop:
    jal  __peekc
    bltz $v0, __rs_end
    jal  __isws
    bnez $t9, __rs_end
    sb   $v0, 0($a2)
    addiu $a2, $a2, 1
    @ADV
    b    __rs_loop
__rs_end:
    sb   $zero, 0($a2)
    lw   $ra, 4($sp)
    addiu $sp, $sp, 8
    jr   $ra

# ---- __read_float: $f0 = next float. digits [. digits] [e|E [+-] digits].
#      mantissa in the double $f12, net decimal exponent in $a3, one scaling
#      step by an exact power of ten, then cvt.s.d. Frame: 0 neg, 4 exp sign.
#      $a2 = seen-dot flag, then the exponent value.
__read_float:
    addiu $sp, $sp, -16
    sw   $ra, 12($sp)
    jal  __skipws
    sw   $zero, 0($sp)
    mtc1 $zero, $f12
    mtc1 $zero, $f13
    ldc1 $f14, __k_ten
    move $a3, $zero
    move $a2, $zero
    jal  __peekc
    li   $t8, 45
    bne  $v0, $t8, __rf_plus
    li   $t8, 1
    sw   $t8, 0($sp)
    b    __rf_sign
__rf_plus:
    li   $t8, 43
    bne  $v0, $t8, __rf_loop
__rf_sign:
    @ADV
__rf_loop:
    jal  __peekc
    li   $t8, 46
    bne  $v0, $t8, __rf_digit
    bnez $a2, __rf_exp
    li   $a2, 1
    @ADV
    b    __rf_loop
__rf_digit:
    addiu $t8, $v0, -48
    sltiu $t9, $t8, 10
    beqz $t9, __rf_exp
    mtc1 $t8, $f0
    cvt.d.w $f16, $f0
    mul.d $f12, $f12, $f14
    add.d $f12, $f12, $f16
    beqz $a2, __rf_adv
    addiu $a3, $a3, -1
__rf_adv:
    @ADV
    b    __rf_loop
__rf_exp:
    jal  __peekc
    li   $t8, 101
    beq  $v0, $t8, __rf_e
    li   $t8, 69
    bne  $v0, $t8, __rf_scale
__rf_e:
    @ADV
    move $a2, $zero
    sw   $zero, 4($sp)
    jal  __peekc
    li   $t8, 45
    bne  $v0, $t8, __rf_eplus
    li   $t8, 1
    sw   $t8, 4($sp)
    b    __rf_esign
__rf_eplus:
    li   $t8, 43
    bne  $v0, $t8, __rf_edig
__rf_esign:
    @ADV
__rf_edig:
    jal  __peekc
    addiu $t8, $v0, -48
    sltiu $t9, $t8, 10
    beqz $t9, __rf_eend
    slti $t9, $a2, 1000
    beqz $t9, __rf_eadv
    sll  $t9, $a2, 3
    sll  $v1, $a2, 1
    addu $a2, $t9, $v1
    addu $a2, $a2, $t8
__rf_eadv:
    @ADV
    b    __rf_edig
__rf_eend:
    lw   $t8, 4($sp)
    beqz $t8, __rf_eadd
    subu $a2, $zero, $a2
__rf_eadd:
    addu $a3, $a3, $a2
__rf_scale:
    ldc1 $f16, __k_one
    move $t8, $a3
    bgez $t8, __rf_abs
    subu $t8, $zero, $t8
__rf_abs:
    li   $t9, 300
    ble  $t8, $t9, __rf_pow
    move $t8, $t9
__rf_pow:
    beqz $t8, __rf_apply
    mul.d $f16, $f16, $f14
    addiu $t8, $t8, -1
    b    __rf_pow
__rf_apply:
    bltz $a3, __rf_div
    mul.d $f12, $f12, $f16
    b    __rf_fin
__rf_div:
    div.d $f12, $f12, $f16
__rf_fin:
    cvt.s.d $f0, $f12
    lw   $t8, 0($sp)
    beqz $t8, __rf_done
    neg.s $f0, $f0
__rf_done:
    lw   $ra, 12($sp)
    addiu $sp, $sp, 16
    jr   $ra

# ---- __atoi: $a0 = string. $v0 = value (leading whitespace, sign, digits).
#      leaf; clobbers $a0 $a3 $v0 $v1 $t8 $t9
__atoi:
    move $v0, $zero
    move $a3, $zero
__at_ws:
    lb   $t8, 0($a0)
    li   $t9, 32
    beq  $t8, $t9, __at_skip
    addiu $t9, $t8, -9
    sltiu $t9, $t9, 5
    beqz $t9, __at_sign
__at_skip:
    addiu $a0, $a0, 1
    b    __at_ws
__at_sign:
    li   $t9, 45
    bne  $t8, $t9, __at_plus
    li   $a3, 1
    b    __at_adv
__at_plus:
    li   $t9, 43
    bne  $t8, $t9, __at_dig
__at_adv:
    addiu $a0, $a0, 1
__at_dig:
    lb   $t8, 0($a0)
    addiu $t8, $t8, -48
    sltiu $t9, $t8, 10
    beqz $t9, __at_end
    sll  $t9, $v0, 3
    sll  $v1, $v0, 1
    addu $v0, $t9, $v1
    addu $v0, $v0, $t8
    addiu $a0, $a0, 1
    b    __at_dig
__at_end:
    beqz $a3, __at_ret
    subu $v0, $zero, $v0
__at_ret:
    jr   $ra

# ---- __print_pad: $a0 = value >= 0, $a1 = width (0..9). Prints exactly
#      `width` digits with leading zeros (low digits if the value is longer).
#      leaf; clobbers $v0 $v1 $a0 $a2 $a3 $t8 $t9
__print_pad:
    addiu $sp, $sp, -16
    beqz $a1, __pp_done
    li   $a2, 10
    move $t8, $a1
__pp_fill:
    addiu $t8, $t8, -1
    div  $a0, $a2
    mflo $a0
    mfhi $t9
    addiu $t9, $t9, 48
    addu $v1, $sp, $t8
    sb   $t9, 0($v1)
    bnez $t8, __pp_fill
    move $a3, $zero
__pp_out:
    addu $v1, $sp, $a3
    lbu  $a0, 0($v1)
    li   $v0, 11
    syscall
    addiu $a3, $a3, 1
    bne  $a3, $a1, __pp_out
__pp_done:
    addiu $sp, $sp, 16
    jr   $ra

# ---- __print_float: $f12 = single. Prints like C "%f" (6 digits, round half
#      to even), also inf / -inf / nan. Values < 2^31 go through doubles
#      (exact); larger values are m * 2^e, printed with a base 1e9 digit array.
#      Frame: 0..23 limbs, 24 fraction digits, 28 limb index, 44 saved $ra.
__print_float:
    addiu $sp, $sp, -48
    sw   $ra, 44($sp)
    mfc1 $t8, $f12
    srl  $t9, $t8, 23
    andi $t9, $t9, 255
    li   $v1, 255
    bne  $t9, $v1, __pf_finite
    sll  $t9, $t8, 9
    bnez $t9, __pf_nan
    bgez $t8, __pf_inf
    li   $a0, 45
    li   $v0, 11
    syscall
__pf_inf:
    la   $a0, __s_inf
    b    __pf_str
__pf_nan:
    la   $a0, __s_nan
__pf_str:
    li   $v0, 4
    syscall
    b    __pf_ret
__pf_finite:
    bgez $t8, __pf_pos
    li   $a0, 45
    li   $v0, 11
    syscall
    sll  $t8, $t8, 1
    srl  $t8, $t8, 1
__pf_pos:
    mtc1 $t8, $f12
    li   $t9, 0x4F000000
    bge  $t8, $t9, __pf_bigint
    cvt.d.s $f14, $f12
    ldc1 $f16, __k_2p23
    c.lt.d $f14, $f16
    bc1f __pf_big
    trunc.w.d $f0, $f14
    cvt.d.w $f2, $f0
    b    __pf_have
__pf_big:
    mov.d $f2, $f14
__pf_have:
    sub.d $f16, $f14, $f2
    ldc1 $f18, __k_1e6
    mul.d $f16, $f16, $f18
    trunc.w.d $f0, $f16
    mfc1 $a2, $f0
    cvt.d.w $f18, $f0
    sub.d $f16, $f16, $f18
    ldc1 $f18, __k_half
    c.lt.d $f18, $f16
    bc1t __pf_up
    c.eq.d $f16, $f18
    bc1f __pf_noup
    andi $t8, $a2, 1
    addu $a2, $a2, $t8
    b    __pf_noup
__pf_up:
    addiu $a2, $a2, 1
__pf_noup:
    li   $t8, 1000000
    blt  $a2, $t8, __pf_ipart
    subu $a2, $a2, $t8
    ldc1 $f18, __k_one
    add.d $f2, $f2, $f18
__pf_ipart:
    sw   $a2, 24($sp)
    trunc.w.d $f0, $f2
    mfc1 $a0, $f0
    li   $v0, 1
    syscall
__pf_frac:
    li   $a0, 46
    li   $v0, 11
    syscall
    lw   $a0, 24($sp)
    li   $a1, 6
    jal  __print_pad
__pf_ret:
    lw   $ra, 44($sp)
    addiu $sp, $sp, 48
    jr   $ra
__pf_bigint:
    sll  $a2, $t8, 9
    srl  $a2, $a2, 9
    li   $t9, 0x800000
    or   $a2, $a2, $t9
    srl  $a3, $t8, 23
    addiu $a3, $a3, -150
    sw   $a2, 0($sp)
    sw   $zero, 4($sp)
    sw   $zero, 8($sp)
    sw   $zero, 12($sp)
    sw   $zero, 16($sp)
    sw   $zero, 20($sp)
    li   $a1, 1
    li   $a0, 1000000000
__pb_mul:
    beqz $a3, __pb_print
    move $v1, $zero
    move $t8, $zero
__pb_limb:
    sll  $v0, $t8, 2
    addu $v0, $v0, $sp
    lw   $t9, 0($v0)
    sll  $t9, $t9, 1
    addu $t9, $t9, $v1
    sltu $v1, $t9, $a0
    xori $v1, $v1, 1
    beqz $v1, __pb_store
    subu $t9, $t9, $a0
__pb_store:
    sw   $t9, 0($v0)
    addiu $t8, $t8, 1
    blt  $t8, $a1, __pb_limb
    beqz $v1, __pb_next
    sll  $v0, $a1, 2
    addu $v0, $v0, $sp
    li   $t9, 1
    sw   $t9, 0($v0)
    addiu $a1, $a1, 1
__pb_next:
    addiu $a3, $a3, -1
    b    __pb_mul
__pb_print:
    sw   $zero, 24($sp)
    addiu $a1, $a1, -1
    sw   $a1, 28($sp)
    sll  $v0, $a1, 2
    addu $v0, $v0, $sp
    lw   $a0, 0($v0)
    li   $v0, 1
    syscall
__pb_more:
    lw   $a1, 28($sp)
    beqz $a1, __pf_frac
    addiu $a1, $a1, -1
    sw   $a1, 28($sp)
    sll  $v0, $a1, 2
    addu $v0, $v0, $sp
    lw   $a0, 0($v0)
    li   $a1, 9
    jal  __print_pad
    b    __pb_more
"""

RUNTIME_ASM = _ASM.replace("@ADV", _ADV)
